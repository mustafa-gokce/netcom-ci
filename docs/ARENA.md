# Arena: a multiplayer game server, a terminal client and bots

The fourth case study of netcom is an authoritative real-time game server as such servers run in production: a fixed
tick, compact snapshots and deltas, sessions that survive a reconnect, a terminal player client with prediction and
interpolation, bots and golden replays, anti-cheat, a lobby that places rooms by load, spectators that only get what
somebody watches, a load day with a tick budget, and an optional lecture with UDP snapshots over the draft API. This
document is the design of `apps/arena`; it is written in L096 and grows with the lectures L097 to L108. The wire format
is chapter 10 of [PROTOCOL.md](PROTOCOL.md), the ports are in the port table of [OVERVIEW.md](OVERVIEW.md) and the
keys and tickets in [SECURITY.md](SECURITY.md).

## 1. What the seed lacked

The broadcaster seed of L096 sends the whole state on one `PUB` every 100 ms without topics or sequences, sleeps against
the slow joiner, ignores every send error and runs `eval()` on the input of a player. The arena replaces each of these:
the server alone simulates (clients send intent, never positions), a fixed tick drives the world, every channel has a
sequence and a keyframe, a joiner gets a keyframe at once, every send result is counted, and an input is three
integers that the room checks before the world sees them.

## 2. Architecture

| Process | Threads | Sockets |
|---|---|---|
| `netcom_arena_lobby` | `Lobby` (one `GenericWorker`), `SpectatorProxy` (one `GenericWorker`) | `ROUTER` of players and room nodes; `PAIR` to the proxy; proxy `XSUB` to every node, `XPUB` of the spectators |
| `netcom_arena_room` | `RoomServer` (network), `RoomSimulation` (rooms and tick) | `ROUTER` of the sessions, `DEALER` to the lobby, `PAIR` between the two threads; snapshot `PUB`, spectator `XPUB` |
| `netcom_arena_player` | main thread, one `Reactor` | session `DEALER`, snapshot `SUB`, lobby `RequestClient` |
| `netcom_arena_bots` | main thread, one `Reactor` for each bot | the sockets of a player for each bot |
| `netcom_arena_replay` | main thread | none for a file, a conflated `SUB` with `--watch` |

A player asks the lobby for a room (`MATCH_REQUEST`), gets the endpoints of a room node, the CURVE key of the node and a
join ticket (`MATCH_RESPONSE`), connects a `DEALER` whose routing id is its session id to the command `ROUTER` of the
node and joins (`JOIN_REQUEST`, `JOIN_RESPONSE`). From then on it sends one `INPUT` per tick and receives the public
state of its room on the snapshot `SUB` and its own view on the session. A player without a lobby joins a node directly
with `--room`, which serves open rooms when it has no ticket key.

### 2.1 Threads of a room node

The network thread (`RoomServer`) owns every session socket: it checks joins, tickets, bans and rate limits, keeps the
sessions and their heartbeats, and reports the node to the lobby. The simulation thread (`RoomSimulation`) owns the
rooms, the tick clock, the snapshot `PUB` and the spectator `XPUB`. The two threads talk over one inproc `PAIR` only;
the network thread starts and stops the simulation worker from its own thread. A session id never crosses into the
simulation thread, the simulation addresses a seat by room id and entity id.

Every message on the `PAIR` is two frames: the command byte of `SimulationCommandType` and a MessagePack array.

| Command | Direction | Array |
|---|---|---|
| `JOIN` | network to simulation | join token (uint64), room id (0 for any room of the node), name |
| `JOINED` | simulation to network | join token, status (`ArenaStatusType`), room id, entity id, tick, seed |
| `INPUT` | network to simulation | room id, entity id, the bytes of the `INPUT` envelope |
| `NACK` | network to simulation | room id, entity id, channel, last tick |
| `LEAVE` | network to simulation | room id, entity id |
| `LOST` | network to simulation | room id, entity id |
| `RESUME` | network to simulation | room id, entity id; the next player snapshot is a keyframe |
| `SEND` | simulation to network | room id, entity id, message type, envelope body |
| `KICK` | simulation to network | room id, entity id, `KickReasonType` |
| `REPORT` | simulation to network | capacity, player count, tick time p99 in microseconds, rooms with their player names |

### 2.2 The tick

`TickClock` is a fixed-timestep accumulator on the injected clock: tick n is due at the start plus n periods of
`TICK_PERIOD_MSEC` (50 ms, 20 Hz). The simulation thread replaces the loop of its worker: it waits in the reactor until
the next tick is due and runs the due ticks from `maintain()`. The reactor alone wakes only every poll period of 100 ms,
which would run two ticks at once every time. A late wake-up runs at most `MAXIMUM_CATCH_UP_TICKS` ticks and drops the
rest of the periods with a count; the tick numbers stay consecutive, so inputs by tick stay valid. The step of all rooms
of a node is timed: its p50 and p99 are statistics, a step above `TICK_BUDGET_MSEC` is counted, and the load day fails
when the p99 exceeds the budget.

### 2.3 The world

`World` is deterministic: the same seed and the same inputs per tick give the same checksum on every compiler and
platform. Positions are integers in world units, 256 per map cell. The map (60 x 20 cells, a border and seeded wall
segments) and the spawn points come from the raw output of an `std::mt19937`; the std distributions differ between
standard libraries and are never used. Containers are ordered. One step applies the inputs in rising entity id order
(move, face, fire with a cooldown), moves the projectiles, applies hits and pickups and counts the timers down. An entity
id that is freed returns only after `ENTITY_ID_REUSE_TICKS`, so no client applies an old delta to a new entity. The
checksum is the CRC32 of the tick and every entity field in network byte order. `getMovedPlayer()` is the one movement
rule, used by the room and by the prediction of the client.

### 2.4 Snapshots

Every channel has a `SnapshotBuilder`: a keyframe on the first tick, every `KEYFRAME_INTERVAL_TICKS` ticks and after a
`NACK`, a delta on the other ticks. A delta is always against the latest keyframe, so a lost delta costs nothing and
only a missing keyframe is NACKed. A client that gets a delta whose keyframe tick it does not hold sends one `NACK` for
the channel and waits a keyframe interval before the next one.

| Channel | Path | Content |
|---|---|---|
| room | snapshot `PUB`, topic `room.<id>.`, two frames with the topic sequence | pickups and the roster, what every player and spectator may see |
| player | session `ROUTER` to the player `DEALER` | the view of the player through `InterestFilter`, with its acknowledged input sequence |
| spectator | spectator `XPUB`, topic `spectate.<id>.`, one frame | the full state `SPECTATOR_DELAY_TICKS` old, keyframes only, only while subscribed |

A topic ends with a dot, so a subscription to `room.1.` never receives room 10. A subscription is no authorisation: a
client that subscribes to the empty prefix receives every room topic, which is why the room topic carries public state
only and the positions of players and projectiles go over the session (L105).

### 2.5 Sessions

A session id is 16 random bytes of libsodium, chosen by the client and set as the routing id of its `DEALER`. The
`ROUTER` runs with `router_handover`, so a client that reconnects with the same session id takes the routing id over and
its session resumes in its seat with a keyframe. The session id is the only secret of a session: it is never logged,
published or sent to another session, and under the NULL mechanism it crosses the network in clear (CURVE closes this).

| State | Enters when | Leaves when |
|---|---|---|
| `JOINING` | a join passed the checks of the network thread | the simulation answers |
| `PLAYING` | the join was accepted | `SESSION_TIMEOUT_MSEC` without input or heartbeat, a leave, a kick |
| `LOST` | the session fell silent; the player stands still | a message of the same session id, `SESSION_EXPIRY_MSEC` |
| `REJOINED` | a lost session came back; it gets a keyframe | the next input |
| `LEFT` | a leave, a kick or the expiry; the seat is freed | never |

ZMTP heartbeats (`heartbeat_ivl`, `heartbeat_timeout`) close dead connections, but a `ROUTER` does not tell its owner,
so the room detects a lost player with a `HeartbeatTracker` fed by inputs and application heartbeats.

### 2.6 The client

`PlayerClient` runs its sockets, its timers, the keys and the frames on one `Reactor`. The keys are read from
`maintain()` without blocking through `Terminal::readKey`, never as a poll item. A terminal reports no key release, so a
key counts as held for `KEY_HOLD_MSEC` after its last press. The own player is predicted from the unacknowledged inputs
with `World::getMovedPlayer()` and corrected when the acknowledged state differs by more than the reconciliation
tolerance. The others are drawn `INTERPOLATION_DELAY_MSEC` in the past between the two snapshots around that time, with
a clock offset estimated from the ticks of the snapshots. A room that stays silent makes the client rejoin with its
`RetryPolicy`; when the policy is exhausted the client gives up and shows its `RetryReport`, no client retries forever.

The trace of `--trace FILE` is a CSV file with the header `time_ms,kind,entity,tick,x,y`: one `true` line for the
position of each entity in the newest snapshot at the time of its tick, one `received` line at the time the snapshot
arrived, one `predicted` line for the own player and one `rendered` line for each drawn entity per frame. The chart of
L102 plots the three kinds of one entity against the time.

### 2.7 Bots and replays

`BotClient` drives the client core of a player with a behaviour: `random` (a seeded walk that fires now and then),
`scripted`, `idle`, and the cheats `speed-hack` and `input-flood`. A script has one step per line, a tick count and the
keys `w`, `a`, `s`, `d` and `f` or `-` for none, such as `20 dw`; `#` starts a comment line and the script repeats.

`ReplayRecorder` writes one `MessageJournal` per match, `room-<id>-<seed>.replay`, and refuses a file that exists. Its
records are the header, every join and leave, the inputs of every tick and the checksum of every keyframe tick; the
payload of each record is a MessagePack array.

| Record type | Payload |
|---|---|
| `HEADER` | arena version, room id, seed, tick period in milliseconds |
| `PLAYER_JOINED` | tick, entity id, name |
| `PLAYER_LEFT` | tick, entity id |
| `TICK_INPUTS` | tick, an array of `[entity id, input sequence, input flags]` |
| `CHECKSUM` | tick, checksum |
| `END` | last tick |

`ReplayPlayer` rebuilds the world from the seed and feeds it the recorded inputs; it reads with the streaming reader, so
a match cut by a crash replays up to the torn record. The golden leg of `tests/e2e/arena_replay_test.sh` replays
`tests/test_data/arena/golden_match.replay` and compares its final checksum with `golden_match.checksum`.

### 2.8 Lobby, placement and failover

Room nodes report to the lobby every `NODE_REPORT_PERIOD_MSEC` with a `NODE_REPORT` (endpoints, CURVE key, free
capacity, player count, tick time p99 and the rooms with the names of their players) and a node token of the ticket key.
The lobby tracks the nodes with a `HeartbeatTracker`; a node silent for `NODE_TIMEOUT_MSEC` is dead. New rooms go to the
least loaded node through a `WorkerSelector` with `LEAST_LOADED`: one worker per node, one credit per free room, the
credit back when a room closes. A match fills the open rooms first and counts the tickets that the nodes have not
reported yet. When a node dies, the lobby gives every player of each of its rooms a reservation in a new room on a
living node and logs `re-placed N players of room R on node M (match state lost)`; the players rejoin through the lobby
with the room they lost. Their match state is lost by design: replicating it would take the Binary Star and Clone
designs of L049 and L050, as in most session-based games.

### 2.9 Spectators

The spectator `XPUB` of a node runs with `xpub_verbose`, so the simulation sees every subscription and publishes a
spectator topic only while somebody watches it. The `SpectatorProxy` of the lobby connects its `XSUB` to the spectator
endpoint of every living node and binds the spectator endpoint of the lobby. Spectator keyframes are single-frame
messages (the topic, the byte `00`, the envelope), so a spectator `SUB` with `conflate` keeps the newest one and a slow
spectator never stalls a tick; the proxy drops and counts a multipart message, which a conflated socket would tear.
The feed is `SPECTATOR_DELAY_TICKS` old, so a player can not wallhack through it.

## 3. Anti-cheat and abuse

| Threat | Defence | Counter |
|---|---|---|
| speed hack, inputs for future ticks | one input per tick, inputs more than `MAXIMUM_INPUT_LEAD_TICKS` ahead refused | refused inputs, kick |
| input flood | rate limit per session, refused inputs kick after `KICK_REJECTED_INPUT_COUNT` | rate limited, kicks |
| replayed or forged input | rising sequence per session, flags limited to the defined bits | refused inputs |
| wallhack | per-player view through `InterestFilter` on the session, delayed spectator feed | none needed |
| forged join ticket | HMAC of `TokenAuthority`, audience node and room, bound to the name | refused tickets |
| replayed join ticket | nonce table until the expiry of the ticket | reused tickets |
| rogue room node | node token of the ticket key on every report | refused reports |
| spoofed snapshots | CURVE on the command channel with the key pinned from the lobby answer | handshake failures |
| session hijack | unguessable session id, never published; CURVE hides it on the wire | none |

A session kicked for cheating bans its name for `BAN_PERIOD_MSEC`. A ZeroMQ subscription is not an authorisation: ZAP
checks the key of a connection, never its subscriptions.

## 4. Budgets

The bandwidth budget of L098 is bytes per tick x players x tick rate. An entity costs 10 bytes in a keyframe and 3 to
10 bytes in a delta. The table of measured numbers is filled by the load day of L106.

| Players per room | Keyframe bytes per player | Delta bytes per player | Bytes per second per player |
|---|---|---|---|
| 8 | measured in L106 | measured in L106 | measured in L106 |
| 32 | measured in L106 | measured in L106 | measured in L106 |
| 64 | measured in L106 | measured in L106 | measured in L106 |

Every map-form message has at most 8 keys and every test sizes its rooms to the limits of the build, so the arena passes
the small-limit build of `tools/run_small_limit_test.sh` as well.

## 5. Load day

`tests/e2e/arena_load_test.sh` (and `.ps1`) runs a lobby, two room nodes and processes of bots, kills room node 2
halfway and prints the invariant lines: the tick p99 of every node within the budget, every player of the dead node
re-placed, and no bot given up that the lobby could have placed. `--relay PROFILE` sends a quarter of the bots through
`tools/hostile_relay.py`. The script is also the driver of `tools/run_load_test.sh arena`: `--size smoke` is the size of
CI, `--size full` the 1000 bots of L106 in 16 rooms for 60 seconds, `--size soak` 200 bots for 30 minutes with the
resident memory of the room nodes sampled once a second.

## 6. Run book

The run book of the arena (deploys with drained rooms, the metrics of the control statistics with their alerts, a slow
spectator, a dead room node, failing tickets and a full disk of the replays) is completed in L108.
