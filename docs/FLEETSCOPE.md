# fleetscope, the Telemetry Fan-out

fleetscope is the third case study of netcom: the telemetry path of a fleet of devices as IoT and monitoring systems run
it in production. Thousands of devices publish samples, an ingest tier counts, polices and fans them out, a last value
cache and a device registry serve the late joiners, a recorder keeps every durable batch on disk, a dashboard and an
alerter consume the live feed, raw-TCP legacy devices come in through a gateway, devices are enrolled and revoked with
CURVE keys, and a firmware rollout reaches them in waves with credit-based chunk transfer. The code lives in
`apps/fleet/`, the programs are `netcom_fleet_devices`, `netcom_fleet_proxy`, `netcom_fleet_cache`,
`netcom_fleet_recorder`, `netcom_fleet_dashboard`, `netcom_fleet_alerter`, `netcom_fleet_admin` and the load driver
`netcom_fleet_load`. Lectures L083 to L095 build it; release `v1.3.0` closes it.

## 1. Requirements

| Requirement | What it means for fleetscope |
|---|---|
| Two paths | The live path (PUB/SUB) may lose samples and says so; the durable path (PUSH/PULL) blocks instead of dropping and every batch reaches the recorder or a retry report |
| Loss is counted | Every live envelope carries the sequence of its topic as its request id; every subscriber turns a jump into a gap and counts it; the proxy counts what it drops |
| Slow consumers | A slow dashboard never slows the devices, the proxy or a fast consumer; it drops at its high water mark, and gives up and resynchronises past `MAXIMUM_SUBSCRIBER_LAG_COUNT` (Suicidal Snail) |
| Lossless alerter | The alerter has its own XPUB with `XPUB_NODROP` and a bounded queue in the proxy; only a full queue drops, and it counts |
| Late joiners | The last value cache answers a new subscription with the newest value of every matching topic, bounded in topics and age |
| Presence | Devices renew their presence before a time to live passes; the registry expires silent devices and publishes the change (Clone with ephemeral values) |
| Bounded memory | Every table, queue and cache has a maximum in `FleetSettings.h`; a full one refuses or evicts and counts, never grows |
| Bounded retries | A durable batch, a snapshot request, a resubscription and a chunk request retry with `RetryPolicy` (bounded, with backoff and jitter) and end with a `RetryReport` |
| Security | CURVE for every socket that leaves the computer, an allow-list of keys read again when it changes, a publish ACL per device and a subscribe ACL per consumer |
| Legacy devices | Raw TCP devices with the frame of course 1 come in through a STREAM socket; abusive connections are closed |
| Rollout | An image goes out in waves with a canary; a wave whose failures pass the halt percent stops the rollout; a dropout resumes from the first unconfirmed chunk |
| Scale | 100,000 devices in one simulator process, a ramp from 1,000 to 100,000 messages per second to the knee, a tree of regional proxies under a central one |

Not promised: delivery of every live sample. The live path is for the present; whoever needs every sample reads the
durable path or the recording.

## 2. Architecture

```
 devices (netcom_fleet_devices: one PUB, one PUSH, one PUSH of presence per process)
   |  live 5561 (+ local bind 5560)   |  durable 5563             |  presence 5559
   v                                  v                           v
 +---------------------------------------------+         +------------------------------+
 | proxy (netcom_fleet_proxy)                  |         | cache --mode registry        |
 |   ingest XSUB 5561 -> per-prefix counters   |         |   presence PULL 5559         |
 |   publish ACL by ZAP User-Id                |         |   snapshot ROUTER 5565       |
 |   public XPUB 5562 (drops at the HWM)       |         |   updates PUB 5569           |
 |   alerter XPUB 5567 (NODROP + bounded queue)|         +------------------------------+
 |   durable PULL 5563 -> PUSH 5568 (blocks)   |              ^ snapshot   ^ updates
 |   legacy STREAM 5900 (--legacy)             |              |            |
 |   upstream XPUB -> central XSUB (--upstream)|         dashboard, cache --mode mirror
 +---------------------------------------------+
   | 5562            | 5567         | 5568
   v                 v              v
 cache --mode lvc  alerter        recorder (MessageJournal files + index)
   | 5564
   v
 dashboard, netcom_cli listen, tools/interop/fleet_subscriber.py

 netcom_fleet_admin rollout: ROUTER 5566 <- devices fetch chunks; manifests announced through the ingest XSUB 5561
```

Every server program has a control endpoint (`ProgramRunner`), the ports are in the port table of `docs/OVERVIEW.md` and
in `FleetSettings.h`. `--node N` moves every port of a proxy by 100 x N, so three proxy nodes and a central one run
on one computer.

## 3. Topics and names

| Item | Form | Example |
|---|---|---|
| Site | `site` and the number, without padding | `site1`, `site12` |
| Device | the site, `.`, `dev` and four digits | `site1.dev0042` |
| Topic of a sample | the device, `.`, the sensor name | `site1.dev0042.temp` |
| Device prefix | the device and `.` | `site1.dev0042.` |
| Registry topic | the device name; the heartbeat on `~registry` | `site1.dev0042` |
| Manifest topic | `rollout.` and the site | `rollout.site2` |
| Key name | the device with `_` for `.`, as the key store allows letters, digits, `-` and `_` | `site1_dev0042` |
| ZAP User-Id | the device name for a device, the line name for a gateway or a consumer | `site1.dev0042` |

A prefix check is byte by byte and a prefix ends with the separator, so `site1.` never matches `site12.dev0001.temp`.
The empty subscription is allowed only to a consumer whose line lists the empty prefix `""`.

## 4. Sensors

| Kind | Name | Unit | Number type | Scale | Range |
|---|---|---|---|---|---|
| TEMPERATURE | `temp` | °C | INT16 | 100 | -40 to 125 |
| HUMIDITY | `hum` | % | INT16 | 100 | 0 to 100 |
| PRESSURE | `pres` | hPa | FLOAT32 | 1 | 300 to 1100 |
| VOLTAGE | `volt` | V | INT16 | 1000 | 0 to 32 |
| ENERGY | `energy` | kWh | FLOAT64 | 1 | 0 to 10^9 |
| VIBRATION | `vib` | mm/s | FLOAT32 | 1 | 0 to 100 |
| BATTERY | `batt` | % | INT16 | 10 | 0 to 100 |
| SIGNAL | `rssi` | dBm | INT16 | 1 | -120 to 0 |

The quality flags are a bit set: `ESTIMATED` 1, `OUT_OF_RANGE` 2, `STALE` 4, `SENSOR_FAULT` 8, `CLOCK_UNSYNCED` 16. A
sample is stamped with the wall clock of the device; the legacy gateway stamps with its own and sets `CLOCK_UNSYNCED`.

## 5. Messages

Every message is an envelope of `docs/PROTOCOL.md` section 2 whose body is a MessagePack array. fleetscope owns the
message types `0x0300` to `0x03FF` (the library `0x0000` to `0x00FF`, ledger `0x01xx`, jobq `0x02xx`, arena `0x04xx`).
A time is the MessagePack timestamp extension (type -1) of the wall time in milliseconds. Decoding is tolerant where the
format grows: an unknown sensor kind, column or row is skipped and counted, a malformed one refuses the message with
`MALFORMED_PAYLOAD`; building a message outside its limits gives `LIMIT_EXCEEDED`.

| Value | Name | Path | Body |
|------:|------|------|------|
| `0x0301` | `SAMPLE` | live PUB, topic of the sample | [sensor kind, sample time, value, quality flags]; the value is a float 64 for a float sensor and the scaled integer otherwise, both decode |
| `0x0302` | `ROW_BATCH` | durable PUSH | [device name, batch sequence, rows], every row the array of a sample |
| `0x0303` | `COLUMN_BATCH` | durable PUSH | [device name, batch sequence, columns], a column [sensor kind, number type, base time, deltas, values, qualities] |
| `0x0304` | `PRESENCE_UPDATE` | presence PUSH | [device name, presence state, firmware version, sample rate, time to live ms] |
| `0x0305` | `REGISTRY_UPDATE` | registry PUB, topic of the device | [device name, sequence, presence state, firmware version, sample rate, time to live ms, last seen time] |
| `0x0306` | `SNAPSHOT_REQUEST` | DEALER to the registry ROUTER | [prefix, after key, maximum count] |
| `0x0307` | `SNAPSHOT_RESPONSE` | answer | [sequence, entries, complete], at most `SNAPSHOT_PAGE_ENTRY_COUNT` entries |
| `0x0308` | `DEVICE_COMMAND_REQUEST` | DEALER to the devices ROUTER | [device name, command, value]; `SET_RATE` or `GET_RATE` |
| `0x0309` | `DEVICE_COMMAND_RESPONSE` | answer | [device name, command, accepted, value afterwards] |
| `0x030A` | `MANIFEST` | live topic `rollout.<site>` and answers | [rollout id, version, image size, chunk size, chunk count, hash]; the hash is BLAKE2b of 32 bytes over the image |
| `0x030B` | `CHUNK_REQUEST` | DEALER to the rollout ROUTER | [rollout id, device name, chunk index, confirmed chunk count] |
| `0x030C` | `CHUNK` | answer | [rollout id, chunk index, data] |
| `0x030D` | `ROLLOUT_STATUS` | DEALER to the rollout ROUTER | [rollout id, device name, state, version, confirmed chunks, resumes, detail] |
| `0x030E` | `REGISTRY_HEARTBEAT` | registry PUB, topic `~registry` | [sequence, entry count] |

Column bytes are little-endian: the deltas are unsigned 32-bit milliseconds after the base time, the values elements of
the number type (IEEE 754 for the floats), the qualities one byte per sample. `netcom_fleet_devices --print-sizes`
prints the bytes per sample of the row and column layouts in every number type beside the map form and JSON. The golden
files of every message are under `tests/test_data/fleet`, written by `tools/msgpack_reference.py --fleet`.

### Legacy frame

The raw-TCP device of course 1 sends `A5 C3 | VERSION | FLAGS | COUNTER (2) | TYPE (2) | LENGTH (1) | PAYLOAD | CRC32 (4)`,
the numbers little-endian, the CRC32 over version to payload. The sample payload of type `0x0010` is 8 bytes: site number
(1), device number (2), sensor kind (1), value x 100 as a signed 32-bit integer. A connection may send the samples of one
device only, the device of its first sample.

## 6. Loss policy per consumer class

| Class | Socket | High water marks | On overload |
|---|---|---|---|
| Dashboard and analytics | public XPUB | send 10,000, receive 1,000 | the XPUB drops for that subscriber only; the subscriber counts the gap from the sequence and gives up past 10,000 missed messages, then resynchronises from the cache |
| Last value cache | public XPUB | as above | drops like a dashboard; the next value of a topic repairs it |
| Alerter | alerter XPUB with `XPUB_NODROP` | send 100,000, receive 100,000 | a refused send waits in a queue of the proxy of at most 10,000 messages; a full queue drops and counts |
| Recorder | durable PUSH with `ZMQ_IMMEDIATE` | 1,000 each way | the proxy stops reading the durable PULL, the device sends are refused, their `RetryPolicy` retries and reports |

A high water mark is sized as rate x tolerated delay: a dashboard that may lag one second behind a site of 10,000
messages per second needs 10,000; above that, the delay grows without a bound and the data is stale anyway.

## 7. Registry and cache

The registry is Clone with ephemeral values. A presence update creates or renews an entry and increments the global
sequence, which travels in the body; the request id of the envelope is the sequence of the device topic, so a mirror
sees a gap per topic. A mirror subscribes first, keeps the updates, takes the snapshot pages of its prefix, applies the
kept updates whose sequence is above the snapshot sequence and every later one whose sequence is above that of its
entry. A gap, a heartbeat whose entry count differs from the replica, or a silent registry starts a new snapshot with
backoff. A mirror also removes an entry whose time to live passed without an update, the safety net for a lost removal.
The last value cache is `LastValueCache` of the library, bounded by `MAXIMUM_CACHED_TOPIC_COUNT` (the topic updated
longest ago is evicted) and `CACHED_TOPIC_MAXIMUM_AGE_MSEC` (a topic without a value for that long is forgotten).

## 8. Recording

The recorder pulls batches from the durable output of every proxy node and writes them with `MessageJournal` in the
thread of a `RecordWriter`, fed over inproc so the receiving never waits for the disk. A journal file rotates at
`--rotate` bytes. The index `fleet.index` names every file with its number, record count and first and last time; it is
written to `fleet.index.tmp` and renamed, and a reader that finds only the temporary file reads that. The replayer reads
the files of the index only, never a directory listing, paces them by `--speed`, and skips a corrupt record or a torn
tail with a report of its offset.

## 9. Security

The allow-list is a text file, one key per line, `#` starts a comment:

```
device site1.dev0042 KEY
gateway gateway-1 KEY site1. site2.
consumer dashboard-a dashboard KEY site1. site2.
```

`netcom_fleet_admin enrol DEVICE` writes the key pair `site1_dev0042.key` and `.key_secret`, appends the line and prints
the enrolment record without the secret key. Enrolling an enrolled device adds a second line, so both keys work during
a rotation; `revoke DEVICE --public-key KEY` ends the overlap, `revoke DEVICE` removes every line. The proxy reads the
file again when it changes; a text that does not parse keeps the last good configuration. ZAP decides only at the
handshake, so the proxy also checks every publication and subscription against the current table: a revoked device
loses its rights on its open connection with the next table. ZAP domains: `fleet-devices` (ingest XSUB, durable PULL),
`fleet-live` (public XPUB), `fleet-alerter`, `fleet-recorder` (durable PUSH) and `fleet-rollout`.

## 10. Rollout

A plan such as `canary:site1,waves:site2..site4` gives a canary wave and one wave per site. The server announces the
manifest of the open wave on `rollout.<site>` and answers an `IDLE` status of a device of an open wave with the manifest,
so a device that missed the announcement still takes part. A device requests chunks in their order, at most
`CREDIT_WINDOW` in flight beyond its confirmed count; the server serves a chunk only inside that window and only to
`MAXIMUM_CONCURRENT_TRANSFERS` devices at once, the others get `BUSY` and retry with backoff. A device verifies the hash of
the whole image before it activates the version. A wave ends when every device reported updated or failed, or at
`WAVE_TIMEOUT_MSEC`, where the silent ones count as failed; a wave whose failures pass `--halt-at` halts the rollout.
The report of every wave lists updated, resumed and failed devices, bytes and time.

## 11. Alert rules

`apps/fleet/rules.txt` holds one rule per line: `threshold PREFIX SENSOR above|below WARNING ALARM`,
`rate PREFIX SENSOR CHANGE SECONDS` and `silence PREFIX SECONDS`. A threshold leaves WARNING or ALARM only when the value
is back inside the warning limit by one percent of the limit, so a value on the limit does not flap.

## 12. Tests

| Test | What it proves |
|---|---|
| `test_Fleet*`, `test_<Class>` | every class alone with the `MockClock` or the `SharedMockClock`, on inproc endpoints |
| `tests/e2e/fleet_fanout_test.sh` and `.ps1` | devices x seconds through two regional proxies and a central one: the replayed recording equals the generated stream minus the gaps, the gaps equal the reported drops, a proxy killed and restarted; `--relay wan` puts the hostile relay on the regional-to-central link |
| `tests/e2e/fleet_rollout_test.sh` and `.ps1` | two waves through the flaky relay profile: every device updated or reported failed, the hash verified, a forced halt |
| `netcom_fleet_load --size smoke\|full\|soak` | the ramp to the knee and the ten-minute soak; prints `invariant,fleet,NAME,ok\|FAILED,DETAIL` and `measured,fleet,NAME,VALUE,UNIT` lines for `tools/run_load_test.sh` |
