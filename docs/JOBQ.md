# jobq, the Job Broker

jobq is the second case study of netcom: a Majordomo-style job broker as background job systems run in production.
Clients submit jobs to named services, workers register for one service each, and the broker queues, balances,
retries, quarantines and reports. The code lives in `apps/jobq/`, the programs are `netcom_jobq_broker`,
`netcom_jobq_worker`, `netcom_jobq_client` and `netcom_jobq_monitor`, and the wire format is the jobq chapter of
`docs/PROTOCOL.md`. Lectures L071 to L082 build it; release `v1.2.0` closes it.

## 1. Requirements

| Requirement | What it means for jobq |
|---|---|
| Services | A job names a service such as `checksum`; a worker serves exactly one service; the broker answers `mmi.service` with `200` or `404` |
| At-least-once | A job id chosen by the client names a job across retries, restarts and failovers; a job may run twice, the client sees its result once |
| Priorities | `high`, `normal` and `low` lanes picked by weight 4:2:1, so a low job still runs while high jobs wait |
| Deadlines | A job with a deadline that passes before a worker finishes it ends with `DEADLINE_EXPIRED`; a deadline that passed before submission is refused |
| Fairness | Inside a lane the clients take turns, so a client with 10,000 queued jobs does not starve one with 10 |
| Bounded retries | A job whose worker is lost is requeued with attempt + 1, at most `MAXIMUM_ATTEMPT_COUNT` (3) attempts |
| Dead letters | A job that used its attempts is quarantined in a bounded list that an operator reads with `dead-letters SERVICE` |
| Quotas | A client is limited by a token bucket (`CLIENT_BURST_COUNT` 200, one more per 5 ms) and by its unfinished jobs (1000) |
| Bounded memory | Every queue, table and list has a maximum in `JobqSettings.h`; a full queue refuses with `QUEUE_FULL`, never grows |
| Persistence | With `--journal`, an accepted job is on disk before its `ACCEPTED` goes out; a restarted broker replays it |
| Liveness | Heartbeats go both ways; a worker silent for 3 periods is expired and its jobs requeued |
| Large results | A result above the inline limit travels in chunks under a credit window that the client grants |
| Security | CURVE per role (client, worker, monitor, operator), service permissions per key, results only to the submitter |
| Observability | A statistics feed every second, trace events of traced jobs, a control endpoint, a tap for captures |
| Drain | `STOP` or Ctrl-C: refuse new jobs with `DRAINING`, finish the running ones, flush, exit |
| Failover | A Binary Star pair: the backup takes over when the primary is silent and a client asks |

Not promised: exactly-once execution. A worker that finishes a job and dies before its `RESULT` arrives makes the job
run again; the client deduplicates by job id, the service must be idempotent or tolerate a repeat.

## 2. Queue theory in short

With an arrival rate λ jobs per second, a service time S seconds and c workers, the utilisation is ρ = λS / c.
Little's law, L = λW, ties the jobs in the system to their time in the system. As ρ approaches 1 the waiting time
grows without bound, and its tail (p99) grows first: a broker run near full utilisation has a short median and a long
tail. The queue depth per service is therefore the autoscaling signal of the monitor, and the bounded queue with
`QUEUE_FULL` is the backpressure that keeps the broker alive when the workers can not keep up.

## 3. Architecture

```
 clients (DEALER, RequestClient)          monitor (SUB)
        |  5520                                 |  5522
        v                                       |
 +----------------------------------------------+-----------------+
 | broker: one thread, one reactor                                |
 |   client ROUTER  -> SUBMIT, CREDIT, HEARTBEAT                  |
 |   ServiceQueue per service (lanes 4:2:1, client turns, bound)  |
 |   JobTable (state machine), BrokerJournal (MessageJournal)     |
 |   WorkerSelector per service, HeartbeatTracker                 |
 |   BrokerSecurity (policy, quotas), BrokerStatistics (PUB)      |
 |   worker ROUTER  -> READY, RESULT, CHUNK, HEARTBEAT, DISCONNECT|
 |   BrokerPair: peer state PUB 5523, SUB of the peer             |
 +-------------------------------+--------------------------------+
        ^  5521                  ^ 5533 / 5523
        |                        |
 workers (DEALER)          backup broker (ports + 10)
```

- The broker is single-threaded. Every socket belongs to the reactor thread; the program loop calls
  `Reactor::runOnce` and `ProgramRunner::serve` in turn.
- Job bodies are opaque. The broker reads the envelope and the job header and forwards the payload as `bin` without
  decoding it.
- A job is identified at the broker by the client identity and the job id. The client identity is the routing id of
  the client, and with CURVE also the ZAP user id of its key. Two clients may choose the same job id, so the broker
  names a job to its workers by a dispatch id of its own.
- The tap (`--tap ENDPOINT`) puts a steerable `Proxy` with a capture `PUB` in front of the client endpoint. The proxy
  has no CURVE, so `--tap` and `--keys` exclude each other.

| Class | Job |
|---|---|
| `JobqSettings`, `JobqDefinitions` | Limits, ports, periods; message types `0x0200` to `0x02FF`, statuses, states, converters |
| `JobqMessages` | The message catalogue of `docs/PROTOCOL.md` section 10 |
| `JobTable` | Jobs by client identity and job id, the job state machine, retention of finished jobs against duplicates |
| `ServiceQueue` | Bounded queue of one service with priority lanes, client turns, deadline expiry and dead letters |
| `BrokerJournal` | Store and forward journal over `MessageJournal`, replay, torn tail, compaction |
| `BrokerSecurity` | Policy file, access policy of the ZAP domains, service checks, quotas |
| `BrokerStatistics` | Counters, waiting time percentiles, the statistics message |
| `BrokerPair` | Binary Star state machine, peer state publisher and subscriber |
| `Broker` | The broker itself |
| `Worker` | DEALER worker of one service: checksum, burn, render, echo |
| `JobClient`, `JobClientHandler` | Asynchronous client with job ids, resubmission after a failover, deduplication, credit |
| `JobqApplication` | The four programs and their option tables |

## 4. Job states

```
            dispatch              result
  QUEUED -------------> RUNNING ---------> DONE
    ^  \                  |  \
    |   \ deadline,       |   \ deadline, WORKER_FAILED
    |    \ late result     |    \
    |     +--> DONE        |     +--> FAILED
    |                      |
    +---- worker lost -----+  (attempt < maximum)
                           |
                           +--> DEAD_LETTERED  (attempt = maximum)
```

`QUEUED` goes to `RUNNING`, `DONE` (a late result of an earlier attempt), `FAILED` (deadline) or `DEAD_LETTERED`
(recovered with its attempts used). `RUNNING` goes to `QUEUED` (worker lost), `DONE`, `FAILED` or `DEAD_LETTERED`.
`DONE`, `FAILED` and `DEAD_LETTERED` are final: a finished job stays for `RESULT_RETENTION_PERIOD_MSEC` to answer a
duplicate submission, at most `MAXIMUM_RETAINED_JOB_COUNT` of them. `isTransitionAllowed` in `JobTable.h` is the table.

Worker states: `CONNECTING` (connected, no `READY` yet), `READY` (credit left), `BUSY` (no credit), `SUSPECT` (silent
for one heartbeat period), `EXPIRED` (silent for `WORKER_LIVENESS_COUNT` periods, forgotten, its jobs requeued).

Pair states (Binary Star): `PRIMARY` and `BACKUP` at the start, `ACTIVE` and `PASSIVE` after the first peer state. A
passive broker becomes active only when its peer was silent for `PEER_SILENCE_TIMEOUT_MSEC` *and* a client asks; two
active brokers are a fatal error and both stop. No job state is replicated: the backup starts with an empty queue, and
the clients resubmit their unfinished jobs by job id.

## 5. Message flows

Submission and result:

```
client                     broker                              worker
  | SUBMIT(id, header, payload) ->|                                |
  |                               | journal, flush                 |
  |<- ACCEPTED(id, queued) -------|                                |
  |                               |<- READY(version, name, svc, credit)
  |                               |-- JOB(dispatch id, header+attempt, payload) ->|
  |                               |<- RESULT(dispatch id, attempt, DONE, payload) |
  |<- RESULT ---------------------|                                |
```

Refusals: `REJECTED(id, status, limit)` with `QUEUE_FULL`, `QUOTA_EXCEEDED`, `PAYLOAD_TOO_LARGE`, `NOT_AUTHORISED`,
`DRAINING`, `INVALID_HEADER` or `DEADLINE_EXPIRED`. A job that ends without a result gets `FAILED(id, status, attempts,
reason)`. A worker that the broker refuses gets `DISCONNECT(status, reason)` with `UNSUPPORTED_VERSION`,
`NOT_AUTHORISED`, `TOO_MANY_SERVICES` or `NOT_ACTIVE`.

Large result: the worker sends `CHUNK` messages, each an envelope and a data frame, at most as many as the credit
allows (the first `CHUNK_CREDIT_WINDOW` (8) are granted by the submission); the client grants `CHUNK_CREDIT_STEP` (4)
more with `CREDIT` after every 4 chunks; the trailing `RESULT` carries the chunk count, the size and the CRC32 that the
client checks.

Liveness: broker and worker exchange `HEARTBEAT` every `WORKER_HEARTBEAT_PERIOD_MSEC`. A client with unfinished jobs
sends a `HEARTBEAT` request when it heard nothing for `CLIENT_PING_PERIOD_MSEC`; its timeout makes the
`RequestClient` fail over to the next broker, and the client resubmits every unfinished job there.

## 6. Invariants

These hold in every test and are the invariant lines of the end-to-end scripts:

1. Every submitted job ends at the client exactly once: one `onReceivedResult` or one `onFailedJob`.
2. No accepted job is lost: a job accepted by a broker with a journal survives a hard kill of that broker.
3. After a failover, the jobs unfinished at the kill equal the jobs completed after it (the failover test).
4. A result reaches only the client identity that submitted the job.
5. Every queue, table and list stays within its bound; the resident memory of a soak run stays within its band.
6. A job runs at most `MAXIMUM_ATTEMPT_COUNT` times at one broker before it is dead-lettered.
7. Every retry is bounded and ends with a report; no loop waits without a deadline.

## 7. Threat model

The broker serves three kinds of peers over TCP. The assets are the jobs and their results, the availability of the
broker and the integrity of the dead-letter list.

| Threat | Defence |
|---|---|
| A stranger connects | CURVE with ZAP: only the keys of the policy file reach a socket, per domain and role |
| A worker key registers for a service it should not serve | `checkWorker` at `READY` against the services of its key, refused with `DISCONNECT NOT_AUTHORISED` |
| A client floods the queue | Token bucket per client identity, cap of its unfinished jobs, bounded service queues, `REJECTED` with the limit |
| A huge payload | Envelope limits of the library, `MaximumPayloadSize`, `PAYLOAD_TOO_LARGE` before anything is stored |
| A client reads the results of another | Results go to the routing id that submitted the job, and only while it carries the same ZAP user id |
| A client takes over another routing id | `ROUTER_HANDOVER` lets a reconnecting client take its own id back; the broker binds an id to its user id and refuses a change |
| Many routing ids to evade quotas | With CURVE the quota is keyed by the user id; without CURVE the broker is for trusted networks only |
| A poison job crashes workers | Bounded attempts, then the dead-letter list; the failure is reported to the client |
| A malformed message | The library reader with its limits; an error response or a drop, never a crash; counted as `MALFORMED` |
| A monitor reads job payloads | The statistics feed carries counters and trace events, never payloads; the tap is refused with `--keys` |

`docs/SECURITY.md` section 7 has the key layout, the policy file and the checklist of a secured broker.

## 8. Operating the broker

The run book with the commands of the drain, the restart, the failover and the chaos test, and the measured numbers
of the strategies (L078), the flush modes (L077) and the large results (L079) are added by the lectures that measure
them; numbers are always given with the machine they come from.
