# Security

This document describes what the security of netcom protects, how the keys are handled and how the ZAP handler decides
who may connect. It is the source of the lectures L052 to L054 and L092. The chapters of the case studies are added with
their lectures.

## 1. Threat model

ZeroMQ 4.3.5 secures a connection between two sockets. It does not secure a system. The table lists the threats of a
message system, the layer of netcom that stops each one and what stays open.

| Threat | Stopped by | What stays open |
|---|---|---|
| Eavesdropping on the network | CURVE: every message after the handshake is encrypted with ephemeral keys, so a later theft of a key does not decrypt old traffic (forward secrecy) | Endpoints, the number of messages and their sizes stay visible. NULL and PLAIN send everything in clear text |
| Tampering with a message | CURVE: every message carries an authentication tag and a nonce that counts up | Nothing on a NULL connection |
| Replay of a recorded message | CURVE: a repeated or reordered nonce closes the connection, and a recorded connection can not be played again because its keys were ephemeral | CURVE does not stop a client that sends the same request again on a new connection. The envelope carries a request id and the sent time, so the application can refuse a request id that it saw and a sent time outside its window; the ledger server of lecture L064 does so |
| Impersonation of the server | CURVE with server key pinning: the client knows the public key of its server in advance | A client that does not pin the key talks to whoever answers |
| Impersonation of a client | ZAP: the `ZapHandler` checks the public key of every client against an allow list | A stolen secret key is an allowed client until the key is revoked |
| Unknown peer | ZAP: a domain, an address or a key that the policy does not list is denied | Without a running handler libzmq 4.3.5 lets every CURVE client in, see section 5 |
| Denial of service | `maxmsgsize` (the maximum message size of the build), the maximum frame count, the handshake timeout, the heartbeat timeouts, the high water marks, the maximum socket count, the MessagePack limits of the decoder, the per-peer `RateLimiter` of the `RouterServer` | A client that is allowed may still send as many valid messages as its rate allows. A REP socket that receives a request above the maximum frame count answers it with an error, so that it does not stall |
| Key theft | Key files outside the repository, the permissions of the deploy scripts, no secret in a log, a constant or a test | Anybody who reads the secret key file is that client or that server |
| Metadata exposure | Nothing in ZeroMQ: addresses, ports, timing and sizes are visible to the network | A VPN or a terminator such as stunnel hides them. TLS is not part of stable ZeroMQ 4.3.5 |
| A subscription is not an authorisation | Nothing in ZeroMQ. ZAP decides who connects, never what a connected peer subscribes to. A proxy that must restrict the topics reads the subscription messages itself and checks the prefixes against the User-Id of the peer | A PUB socket sends to every peer whose subscription matches. Any allowed peer may subscribe to the empty prefix and receive everything |
| Remote code execution through input | Decoders with limits and no evaluation of received text. `eval()` of remote input is remote code execution | An application that runs a received command string |

### Mechanisms

| Mechanism | Credentials | Confidentiality | Use |
|---|---|---|---|
| NULL | none | none | an inproc link, a loopback link in a test, a link behind a VPN |
| PLAIN | user name and password in clear text | none | only on a link that another layer secures; the same ZAP handler serves it |
| CURVE | Curve25519 key pairs | yes, with forward secrecy | every link that leaves one computer |
| GSSAPI | Kerberos | optional | not used by netcom; the `ZapHandler` answers 500 to its requests |

CURVE does not authorise. A key that completes the handshake is a key that was able to start the handshake, and nothing
more until the ZAP handler has decided.

## 2. CURVE key handling

- A key pair is two keys of 32 bytes. libzmq writes them as texts of 40 characters in the Z85 encoding.
  `CurveKeys::generate()` creates a pair, `CurveKeys::getPublicKey()` derives the public key from a secret key, and
  `CurveKeys::getZ85Text()` and `getZ85Bytes()` convert. Every call of the C API is checked for `-1` and for a null
  pointer, because cppzmq has no key helpers.
- The server holds its own pair. The client holds its own pair and the public key of the server, which pins the server.
  A client that pins a wrong key or a swapped key, its own public key in the place of the key of the server, fails its
  handshake, and the server reports `HANDSHAKE_FAILED_PROTOCOL` on its monitor. A key with a trailing newline has 41
  characters and does not get that far: `CurveKeys::getKeyStatusType()` says `WRONG_SIZE` and the socket does not open,
  it reports `OPTION_FAILED`. `KeyStore` drops the line end when it reads its own files.
- A key file has two lines at most: `<name>.key` holds the public key and `<name>.key_secret` holds both keys.
  `KeyStore` takes its directory at run time. A name may hold only letters, digits, minus and underscore, and no name of
  a Windows device, so no file outside the directory is touched. `loadKeyPair()` checks that the secret key gives the
  public key.
- A secret key is never printed, never logged and never a constant of a program or of a test. The tests generate their
  keys at run time. A program that must show a key shows the public key only.
- The library holds no platform code (rule R-259): no file under `security/` uses a platform macro or a call of one
  operating system. So `KeyStore` creates its files with the permissions that the umask of the process gives them, and
  it replaces a file of the same name. The permissions of a secret file are set by the deploy scripts of lecture L108, for example
  `chmod 600` on Linux and an access list for the user on Windows. A key directory must be readable by the service user
  only. A secret file must never be in a repository, in an image of a container or in a backup that other people read.
- Options beyond a file are an environment variable, a secret that the platform mounts and the key store of the
  operating system. An environment variable is visible to every process of the same user and often to its children and
  to crash dumps. A mounted secret is a file and has the same permission question. The key store of the operating system
  is the best place and needs platform code, which belongs to the program and not to the library.
- A key is rotated by an overlap window: the server accepts the old and the new public key of a device for a time, the
  device switches, then the old key is removed from the policy and the policy is reloaded.

## 3. Hardening limits

Each limit stops one attack. The values come from `core/include/Settings.h` and from the build values of the
`CMakeLists.txt`.

| Limit | Attack |
|---|---|
| `ZMQ_MAXMSGSIZE`, the maximum message size of the build | a peer that announces a huge frame |
| The maximum frame count of the build | a peer that sends a message of thousands of empty frames |
| The handshake timeout | a peer that opens a connection and never finishes the handshake |
| The heartbeat period and timeout | a peer that vanishes and holds its resources |
| The high water marks | a slow or malicious peer that makes the sender queue without bound |
| The maximum socket count | a program that opens sockets without bound |
| The per-peer `RateLimiter` of the `RouterServer` | an allowed peer that sends valid requests as fast as it can |
| The MessagePack limits of the decoder | a small message that claims a huge array, map or string, or a deep nesting |
| Authentication before decoding | an unknown peer that makes the program decode its bytes |

## 4. The ZAP handler

`ZapHandler` is a worker with a thread of its own. It opens a REP socket in that thread and binds it to
`inproc://zeromq.zap.01` in the shared context. libzmq sends one request for every handshake of a socket that has a
security mechanism, and the handler answers it. The frames of a request, as RFC 27 gives them, are the version `1.0`, a
request id, the domain, the address of the peer, the identity, the mechanism and the credentials. The reply holds the
version, the request id, a status code, a status text, the user id and the metadata.

| Status | Meaning |
|---|---|
| 200 | the peer may connect, the user id becomes the `User-Id` property of every message of that connection |
| 400 | the peer is denied, the monitor reports `HANDSHAKE_FAILED_AUTH` with the code as its value |
| 500 | the handler could not decide, for example for a malformed request or a mechanism that it does not serve |

## 5. The ZAP policy

- The ZapHandler must start before any secured bind. Without a handler on the ZAP endpoint libzmq 4.3.5 does not fail:
  it lets every CURVE client in. `ZapHandler::start()` returns when its socket is bound, and only then may a secured
  socket bind. `tests/test_Pitfalls.cpp` shows a stranger that gets in before the handler runs and is refused after it
  started.
- One handler serves the whole context. A second handler fails to bind and `start()` reports it.
- `AccessPolicy` is a pure decision table, tested without a socket. It works per ZAP domain. A domain that it does not
  know is denied, and a domain without a rule is denied. The policy checks the domain itself because the option
  `ZMQ_ZAP_ENFORCE_DOMAIN` is a draft option in libzmq 4.3.5. A CURVE server that has no domain set asks the handler with
  an empty domain, which no rule allows.
- A denied address list wins over every allow rule. An allowed address list, when a domain has one, restricts the peers
  to those addresses. This replaces the deprecated `tcp_accept_filter`.
- A CURVE rule allows a public key under a name. The name is the user id and reaches the receiver as the `User-Id`
  message property. A receiver that needs to know the sender checks that the property is not empty.
- A PLAIN rule holds the hash of the password of a user, never the password. `AccessPolicy` checks a password with
  `Crypto::getPasswordValid()`, which is `crypto_pwhash_str_verify()` of libsodium: it hashes the password again with
  the salt and the cost of the stored hash and compares in constant time. `Crypto::getEqual()` is the constant-time
  comparison for the other secrets, such as the session tokens of lecture L065. The hash costs time on purpose, and it runs in
  the thread of the handler, so a burst of PLAIN handshakes waits in line there. Passwords are never constants of a
  program or of a test; the examples and the tests generate them at run time.
- Every denial is logged once by the handler thread with the mechanism, the domain, the address, the status and, for
  CURVE, the public key of the client or, for PLAIN, the user name. The password is never logged. A counter of the denials
  and a counter of the allowed requests are atomic, so any thread may read them.
- The policy is replaced while the handler runs: `reloadAccessPolicy()` assigns the new table under a lock, and the next
  request is decided by the new one. A connection that was open before the reload stays open, because ZAP decides at the
  handshake. A program that must end the connections of a revoked key closes them itself.
- The handler never holds its lock across a socket call. It decides under the lock, leaves the lock and then sends the
  reply.
- A REP socket must always answer, or its next receive stalls. A malformed request, a wrong version, a wrong number of
  frames, a key that is not 32 bytes or a mechanism that the handler does not serve gets the answer 500 with the request
  id that the handler read, and the handler counts it as malformed. A request of more frames than the maximum frame
  count of the build is dropped by the socket and still answered with 500, without a request id. A request of NULL has six
  frames, of CURVE seven and of PLAIN eight. A build with a smaller frame count, such as the small-limit build of the
  tests, refuses the longer requests in this way, and the handler warns about it when it starts.
- A subscription is not an authorisation. ZAP knows the peer at the handshake and is never asked about the topics. The
  fleet proxy of lecture L092 reads each subscription message on its XPUB side, checks the prefix against the allowed
  prefixes of the User-Id and neither applies nor forwards a refused subscription. Where libzmq 4.3.5 does not attach the
  User-Id to subscription messages, one XPUB port per consumer class with its own ZAP domain is the stable alternative.

## 6. Checklist

1. Generate a key pair for every server and every client. Keep the secret files outside the repository.
2. Set the permissions of every secret file in the deploy script.
3. Give every client the public key of its server.
4. Start the `ZapHandler` before the first secured bind and check that `start()` succeeded.
5. Give every secured socket a ZAP domain, and give every domain its rules.
6. Restrict the topics in the application, never through a subscription.
7. Read the denial log after every deployment.
8. Reload the policy to revoke a key, and close the connections of the revoked key.

## 7. The ledger

The threat model of the banking ledger is section 3 of `docs/LEDGER.md`; this chapter lists the keys and the rules.

- Key directory (`--keys`, default `build/keys`): `server.key` and `server.key_secret` of the shards, `clearing.*` of
  the clearing service, `auditor.*` of the audit follower, one public key per client, the allow-list `ledger.access`
  and the session key `session.secret`. `netcom_ledger_admin keygen` writes a key pair and, when it is missing, the
  session key, with the permissions of the secret key files; it never overwrites a file.
- The allow-list has one line per peer, `<role> <name>`, with the roles `client`, `auditor` and `clearing`, and
  `NAME.key` holds the public key of the name. `add-client-key` checks the key before it adds the line, `revoke`
  removes it; the file is written to a temporary file and renamed. The servers read it at the start, so a revoked key
  is refused from the next start on.
- The shard servers and the clearing service serve the ZAP domain `ledger` to every role; the audit feed is the domain
  `ledger-audit` and admits auditors only. A secured program starts its ZapHandler before its first bind, one per
  context. The ZAP user id is the name of the key and is the idempotency scope of every request.
- Users and passwords: `add-user` stores the `crypto_pwhash` hash of a password read from a file or the standard input,
  never from the command line. A login of an unknown user verifies a dummy hash, so the time of the answer does not
  tell which users exist. After five failed logins within ten minutes the user is locked for fifteen minutes; the lock
  is checked before the hash, so a locked user costs no hash time.
- A session token is a `TokenAuthority` token for the audience `ledger`, signed with the session key, valid for fifteen
  minutes and bound to the ZAP user id of the connection that logged in: the same token from another key is
  NOT_AUTHENTICATED. Tokens and passwords are never logged and never part of an audit entry or a stored response.
- Roles: a client acts on the accounts that its user owns; the clearing service sends holds, credits, settlements and
  reversals and may name the owner in a hold; an auditor asks for audit ranges. Any other combination is
  NOT_AUTHORISED and counted.
- `--insecure` turns CURVE, ZAP and the sessions off for the lab; the scope is then `insecure` for every peer, the
  accounts have no owner and every peer may send every request. Every program names the lab mode on the standard
  error when it starts, `netcom_ledger_server` in its `Starting the LedgerServer` line, because the `Started` line ends
  with the endpoint for the scripts. It is never a default and never used by the CI fault scripts.
- Order of the checks of a write: the envelope and the body decode (else MALFORMED_PAYLOAD, counted), the sent time
  lies in the replay window, the role of the key allows the request type, then in one transaction the idempotency
  check, the session, the shard of the accounts, the owner and the book. A retry of a stored request therefore gets its
  stored answer even after its session expired, and a refusal of the role, the session, the shard or the owner is
  never stored, so the retry after a new login works. Only the refusals of the book are final and stored.
- Replay window: a request whose sent time lies more than two minutes before or after the wall clock of the server is
  STALE_REQUEST, never stored and counted as `stale`. It bounds how long the idempotency records must stay against a
  replay; the records stay 24 hours. The window is computed without an overflow for any sent time a peer can send.
  Clients and servers need clocks that agree within the window (NTP); a server clock that jumps by more than the
  window refuses every request until the clocks agree again, which is loud and not silent. The lockout uses the steady
  clock, so a clock jump neither ends nor stretches a lock; a session token carries its expiry as wall time, so a jump
  forward ends the sessions early and the users log in again.
- WRONG_SHARD: a shard answers a request for an account that the ring of `--shards` places on another shard with
  WRONG_SHARD and stores nothing. A given `--shards` must be above `--shard`, the server refuses a shard outside the
  ring with exit code 64; every shard and client of a service needs the same `--shards`.
- STORAGE_FULL: when SQLite reports a full disk or the page limit, the transaction rolls back and the worker turns
  read-only. Writes are refused with STORAGE_FULL at once without touching SQLite, reads go on, the `storage_full`
  statistic is 1, and `maintain()` probes every five seconds whether a write fits again. BUSY, STORAGE_FULL and
  STORAGE_FAILED are transient: they are never stored, so the same request key works after the cause is gone.
- Hardening: the request socket and the audit feed have the socket limits of section 3: the maximum message size
  drops the connection of a peer that sends a larger frame, and the handshake timeout and the heartbeats drop a silent
  peer. The request socket also has the per-peer `RateLimiter` and the pending limit of a peer, whose excess requests
  are answered BUSY. The ledger does not change these values; they come from `core/include/Settings.h` and the build
  values. A peer that ZAP
  denies, or that does not speak CURVE at all, never gets past the handshake, so no byte of it reaches the decoder:
  the first is counted as `zap_denied`, the second fails at the mechanism before ZAP is asked and is visible only as a
  failed handshake in a monitor of the peer.
- Lockout and denial of service: anybody who knows a user name and holds an allowed key can lock that user for fifteen
  minutes with five wrong passwords. This is the price of a lockout against guessing; the lock is bound to the user,
  not to the key, so a stolen key can not guess around it. The failure table is bounded (10000 users, oldest unlocked
  entry evicted first), so many user names can not grow the memory of a server. Parallel logins do not widen the
  budget: the lockout is checked again under the lock after the hash, so a login that started before the lockout and
  ends after it gets ACCOUNT_LOCKED for the right password too, and at most five answers per lockout tell a guess apart.
- Logins cost time: the hash of a login runs outside any transaction but on a worker thread, so a flood of logins from
  allowed keys occupies the workers. The per-peer `RateLimiter` bounds a single key; more workers (`--workers`, up to
  sixteen) or fewer allowed keys bound the rest.

## 7. jobq, the job broker

The job broker of `apps/jobq` (`docs/JOBQ.md`, lecture L080) secures its sockets with one key pair per role and one ZAP
domain per socket. `netcom_jobq_broker --keys DIR` turns CURVE on for every socket of the broker; the other programs
take `--keys DIR/NAME`, which loads their own pair `NAME` and the public key `DIR/broker.key`.

| Socket | Port | ZAP domain | Roles that the policy lets in |
|--------|-----:|------------|-------------------------------|
| client `ROUTER` | 5520 | `jobq-clients` | `client`, `operator` |
| worker `ROUTER` | 5521 | `jobq-workers` | `worker` |
| statistics `PUB` | 5522 | `jobq-monitors` | `monitor`, `operator` |
| peer state `PUB` | 5523 | `jobq-peers` | the other broker, whose key is `broker` as well |

The key directory of a broker holds `broker.key`, `broker.key_secret`, the public key `<name>.key` of every peer and the
policy file `jobq-policy.txt`. Every line of the policy names a key, its role and, for clients, workers and operators,
the services that it may use, comma-separated, `*` for every service; a monitor takes none; `#` starts a comment:

```
# name         role      services
client-a       client    checksum,burn
worker-echo    worker    echo
worker-all     worker    *
monitor        monitor
ops            operator  *
```

A line that the broker does not understand, a role it does not know, a service name of the `mmi.` namespace, a key name
twice, two names with one public key, a name without its `.key` file, an empty policy or a directory without
`broker.key` makes the broker refuse to start, so a typo never opens the broker wider than intended. The whole file is
read before any of it counts, so a reload that fails keeps the policy that was loaded.

- A worker registers for one service. The broker checks the service of `READY` against the services of the ZAP user id
  of the worker and refuses with `DISCONNECT NOT_AUTHORISED`; the key set `worker-echo` of the demo may only serve
  `echo`. A worker name that a worker of another key holds is refused the same way; a new connection of the same key
  takes the name over, which is how a restarted worker comes back, and the jobs of the old connection run again.
- A client may submit to the services of its key. `mmi.service` is open to every client, `mmi.deadletters` only to an
  operator, because the listing names the clients of other keys.
- The identity of a client is its routing id: the text of a routing id of printable ASCII, or `#` and two hex digits
  per byte for any other one, such as the binary routing id that ZeroMQ generates. The identity names the client in the
  job table, the journal, the dead letters and the logs, and must fit the 32 bytes of a peer name; a longer one is
  dropped and counted as malformed.
- A result goes only to the client identity that submitted the job. The broker binds a routing id to the ZAP user id
  of its first message and refuses a message that arrives with the same routing id and another user id, so
  `ROUTER_HANDOVER` lets a client take back its own routing id after a reconnect but never another one. While another
  key holds the routing id, nothing is sent to that connection: a result that waits counts as unroutable, stays with
  its job in the table, and goes to the owner at the next message of the owner (`docs/PROTOCOL.md` section 10.1).
- A payload above `MaximumPayloadSize` does not decode and is answered with an error; the quota check names the same
  limit as a second line of defence.
- Quotas count per user id, so every connection of a key shares them: a token bucket of `CLIENT_BURST_COUNT`
  submissions refilled every `CLIENT_REFILL_PERIOD_MSEC`, and at most `MAXIMUM_CLIENT_QUEUED_JOB_COUNT` unfinished jobs.
  A refusal is `REJECTED` with the limit, so a well-behaved client backs off. The quotas of idle clients are forgotten,
  and the broker keeps at most 65,536 clients and 65,536 quotas, so their number stays bounded.
- The tap of `--tap` is a `Proxy` without CURVE, so the broker refuses `--tap` together with `--keys` (exit code 64).
- Without `--keys` every peer is allowed and only the quotas and the limits apply: a broker without keys belongs on
  a trusted network, and a quota keyed by the routing id does not stop a client that changes its routing id.
- Revoking a key: remove its line and its `.key` file and restart the broker. ZAP decides at the handshake, so only a
  restart ends the open connections of the revoked key.

## 7. The fleet case study

The fleet of lecture L092 runs every device under its own CURVE key. `FleetSecurity` turns one allow-list file into the
`AccessPolicy` of the `ZapHandler` and the `TopicAccessTable` of the proxy, and `netcom_fleet_admin` enrols, rotates
and revokes the keys. The grammar of the file is in `docs/FLEETSCOPE.md` section 9.

| Line | ZAP domains of its key | Topics |
|---|---|---|
| `device NAME KEY` | `fleet-devices`, `fleet-live`, `fleet-rollout` | publishes its own prefix `siteN.devNNNN.` only, subscribes to `rollout.siteN` of its site only |
| `gateway NAME KEY PREFIX...` | `fleet-devices` | publishes its prefixes |
| `consumer NAME dashboard\|analytics KEY [PREFIX...]` | `fleet-live` | subscribes to its prefixes, `""` is every topic |
| `consumer NAME alerter KEY [PREFIX...]` | `fleet-alerter` | subscribes to its prefixes |
| `consumer NAME recorder KEY` | `fleet-recorder` | pulls the durable batches |

- The name of a line is the ZAP User-Id of its key. A device name is the key name with `.` in the place of `_`, so
  `site1.dev0042` holds the key files `site1_dev0042.key` and `site1_dev0042.key_secret`.
- One key belongs to one line, one name to one kind and class. A key on two lines, a key that is not valid Z85, an
  unknown class or a device name of the wrong form refuses the whole file, and the last good configuration stays. A file
  above `MAXIMUM_ALLOW_LIST_SIZE` is refused before it is parsed. A refused text is reported once, and again only when
  the file changes.
- `netcom_fleet_admin enrol DEVICE` needs the public key of the proxy, `netcom_cli keygen --name fleet-proxy` in the
  key directory. It writes the key pair of the device first and the allow-list line after it, so the file never names
  a key whose files are missing. The printed record holds the device, the key name, the public keys of the device and
  of the proxy, the proxy endpoint and the time; the secret file goes to the device by the deploy path, never in the
  record or a log.
- A rotation enrols the device again. Its second line keeps the old key valid until `revoke DEVICE --public-key OLD`
  removes it. `revoke DEVICE` removes every line of the device and keeps the other lines byte for byte.
- Every rewrite of the file writes `FILE.tmp` and renames it over the file with `std::rename`, so a reader sees the old
  or the new text and never a half. Windows does not rename over an existing file, so there the old file is removed
  first; a crash between the two steps leaves the whole new text in `FILE.tmp`.
- The proxy and the admin check the file every `ALLOW_LIST_RELOAD_PERIOD_MSEC` and hand a changed policy to
  `reloadAccessPolicy()`. A revoked key fails its next handshake, `tests/test_FleetSecurity.cpp` proves it with real
  CURVE sockets. Its open connection to the proxy loses its topics with the next table. Its open connection to the
  rollout ROUTER stays until it closes: the image is not secret, and the User-Id check below still binds it to its own
  device.
- The rollout server compares the User-Id of every status and chunk request with the device that the request names. A
  device can not fetch, report or fail for another one; such a request is refused with `MALFORMED_PAYLOAD`, logged and
  counted as stale.
- The key pair `fleet-proxy` is the server key of the proxy and of the secured rollout ROUTER, and the client key with
  which the legacy gateway and the rollout announcements publish into the ingest XSUB. A secured fleet gives it a line
  such as `gateway fleet-proxy KEY rollout. site9.`, with the prefixes of its legacy sites.
- The legacy gateway speaks plain TCP and has no mechanism of its own. Its STREAM endpoint belongs on a private
  interface or behind a VPN. Its limits are its defence: one device per connection, a frame rate, an idle timeout, a
  frame and buffer size and a connection count, see `docs/FLEETSCOPE.md` section 5. Its samples carry `CLOCK_UNSYNCED`
  and the gateway line limits the topics that it may publish.
