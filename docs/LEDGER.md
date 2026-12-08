# Ledger

The banking ledger service of case study 1 (`apps/ledger`, lectures L058 to L070, release v1.1.0): accounts in
several currencies, deposits, withdrawals and transfers that are applied exactly once, an audit trail that a second
party can verify, and a shard layout that grows without moving money by hand. It runs as six programs on one host
or several; SQLite keeps the data of each shard.

## 1. Requirements

1. Money is exact. Amounts are signed 64-bit counts of minor units (cents) with an ISO 4217 currency code; nothing on
   the path of money is a floating point number. Every arithmetic step reports an overflow instead of wrapping.
2. Every change is double entry. An entry is a set of postings in one currency that sum to zero; the money of a shard
   is conserved, and money enters and leaves only through the external account of its currency.
3. A request is applied at most once, and a retry tells the client whether it was. Every mutating request carries a
   16-byte request key; the server stores the response of the request in the same transaction as its entry and
   answers a retry from it.
4. A customer account never goes below zero. Held money of an open cross-shard transfer is not available.
5. Only known peers connect, and only the owner of an account acts on it. CURVE with a ZAP allow-list admits the
   peers, a session token bound to the CURVE key of the connection names the user, roles separate clients, auditors
   and the clearing service.
6. The audit trail is complete and tamper evident. Every entry produces one record in a transactional outbox, chained
   by BLAKE2b-256 hashes; an auditor follows the feed of every shard, fills gaps from the outbox and stores only a
   verified chain.
7. A host can be lost. An online backup plus the audit store of the auditor restore every committed entry on a new
   host.
8. The service scales out by shards. Accounts are placed by a consistent-hash ring; a transfer between shards is a
   saga of the clearing service that never creates or loses money, whatever fails in between.
9. Failures are bounded and reported. Every retry has a limit with backoff and ends with a report; a full disk turns a
   shard read-only instead of corrupting it.

## 2. Invariants

| Invariant | Where it is checked |
|-----------|---------------------|
| The balances of every currency of a shard sum to zero | `AccountBook::getConserved`, `LedgerDatabase::getCurrencyTotals`, `netcom_ledger_admin check` |
| The clearing accounts of all shards sum to zero when no saga is open | `netcom_ledger_admin check` over every shard database and the saga log |
| No customer balance is below zero, no available balance below the held amount | `AccountBook` rules, a CHECK constraint of the accounts table |
| A pair of scope and request key posts at most one entry | `IdempotencyTable`, a UNIQUE constraint of the entries table, `getRepeatedRequestCount` |
| The audit chain of every shard has no gap and every hash chains | `AuditChain::verify`, `netcom_ledger_admin verify-audit`, the audit follower |
| Every saga ends as SETTLED, REVERSED or FAILED | `ClearingSaga`, the saga log, "no saga left open" |

The end-to-end and load scripts print them as the invariant lines that `tools/load_report.py` reads:

```
invariant,ledger,money conserved,ok,<detail>
invariant,ledger,no transfer applied twice,ok,<detail>
invariant,ledger,audit chain valid,ok,<detail>
invariant,ledger,no saga left open,ok,<detail>
```

## 3. Threat model

| Threat | Defence |
|--------|---------|
| A stranger connects | CURVE server sockets, the ZAP allow-list of `ledger.access`; no key, a wrong key and a revoked key are denied and counted |
| A client acts on an account of another user | The session token names the user; the owner of the account must match; a token is bound to the CURVE key of its connection |
| Password guessing | libsodium password hashes (`crypto_pwhash`), a lockout after the maximum number of failures, a per-peer rate limit of `RouterServer` |
| A captured request is sent again later | The replay window on the sent time of the envelope (`STALE_REQUEST`) and the idempotency table within the retention |
| A retry with other content under an old key | The fingerprint of the request content; a mismatch is `DUPLICATE_REQUEST` |
| Malformed or hostile bytes | Strict decoding with limits on every field, `ErrorResponse` instead of a crash, the fuzz target and the hostile tests |
| A changed or deleted audit record | The hash chain; the auditor stops following a broken shard and reports it |
| A full disk, a crash, a lost host | WAL with `synchronous=FULL` by default, `STORAGE_FULL` read-only mode, online backup, restore with replay |
| An operator mistake in the lab mode | `--insecure` is explicit on every program and named in its log line; it is never a default |

Not covered: a compromised server host (it holds the secret keys and the database), denial of service beyond the
per-peer limits, and the clock skew of a client beyond the replay window.

## 4. Architecture

```
netcom_ledger_client ──CURVE──▶ netcom_ledger_server (shard 0) ──PUB audit/shard-0──▶ netcom_ledger_audit
        │                         ZapHandler, WorkerPool of LedgerWorker,          ▲ range requests
        │                         AuditPublisher, SQLite (WAL)                     │
        │                     netcom_ledger_server (shard 1) ──PUB audit/shard-1───┘
        └──CURVE──▶ netcom_ledger_clearing ──hold / credit / settle / reverse──▶ shards 0 and 1
                      ClearingSaga, saga log (MessageJournal)
netcom_ledger_admin: keys, allow-list, users, backup, restore, verify-audit, check (no network)
```

- `LedgerServer` is one shard: a `ZapHandler`, a `WorkerPool` whose frontend is a CURVE `ROUTER` socket, and an
  `AuditPublisher`. Each worker thread handles a request in one `BEGIN IMMEDIATE` transaction on its own database
  connection; SQLite is the single writer of the shard, the workers overlap decoding, authorisation and reads.
- `LedgerClient` places an account on a shard with `ShardMap` (seed and virtual nodes of `LedgerSettings`), sends a
  transfer between shards to the clearing service and retries over the failover list of a shard.
- `AuditPublisher` polls the outbox table and publishes committed records; `AuditFollower` verifies and stores them.
- `ClearingService` runs one `ClearingSaga` per cross-shard transfer and logs every state change before the next
  step; the steps carry request keys derived from the hold key, so a step sent again is applied once.

The default endpoints are the port table of `docs/OVERVIEW.md`: shard N serves requests on 5570 + N, its audit feed on
5572 + N and its control endpoint on 5600 + N; the clearing service uses 5575 and 5605, the audit follower 5606.

## 5. Message flows

The layouts are section 10 of `docs/PROTOCOL.md`.

1. Login: `LoginRequest` → the worker checks the lockout, the password hash and issues a token bound to the ZAP user
   id → `LoginResponse` with the token and its expiry. The client keeps the token in its session file.
2. Transfer on one shard: `TransferRequest` with a request key → replay window → idempotency check → session and
   owner → `AccountBook::transfer` → entry, postings, balances, outbox record and stored response in one transaction
   → `EntryResponse`.
3. Retry: the same envelope again (same request id and sent time) or a new run with `--request-key` → the stored
   response; other content under the same key → `DUPLICATE_REQUEST`.
4. Transfer between shards: `TransferRequest` to the clearing service → saga log → `HoldRequest` (shard of the source)
   → `CreditRequest` (shard of the target) → `SettleRequest` (shard of the source) → `EntryResponse` to the client.
   A refused credit sends `ReverseRequest` and the client gets the refusal.
5. Audit: commit → outbox → `AUDIT_RECORD` publication → follower verifies → store. A gap or a newer `AUDIT_HEAD`
   → `AuditRangeRequest` → `AuditRangeResponse` from the outbox.

## 6. Run book

The run book (start order, key rotation, backup schedule, restore on a new host, full disk, stuck sagas, a broken audit
chain) is written with lecture L070 from the runs of `tests/e2e/ledger_day_test.sh`.

## 7. Measured numbers

The numbers of `tools/run_load_test.sh ledger --size full` (shards, workers, synchronous modes, throughput and
latency percentiles) are recorded here by the integration of the case study, with the machine they were measured on.
