#ifndef NETCOM_LEDGER_WORKER_H
#define NETCOM_LEDGER_WORKER_H

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "../../../core/include/Clock.h"
#include "../../../core/include/Definitions.h"
#include "../../../patterns/include/ServerHandler.h"
#include "../include/LedgerDatabase.h"
#include "../include/LedgerDefinitions.h"
#include "../include/SessionTable.h"

namespace netcom::LedgerWorker {

/*
 * Options of the request handling of a ledger server.
 */
struct LedgerWorkerOptions
{
    std::string databasePath;   // database file of the shard
    std::string shardName;      // name of the shard, such as "shard-0"
    size_t connectionCount = 1; // database connections, one per worker thread
    LedgerDefinitions::SynchronousType synchronousType
        = LedgerDefinitions::SynchronousType::FULL; // synchronous mode of the WAL
    uint64_t maximumPageCount = 0;                  // page limit of the database file, 0 for none
    bool secured = true; // CURVE with ZAP and session tokens, false only for the lab mode
    std::vector<uint8_t> sessionKey; // key of the session tokens, needed when secured
    std::map<std::string, LedgerDefinitions::LedgerRoleType> roles; // role of every ZAP user id
};

class LedgerWorker final : public ServerHandler::ServerHandler
{
public:
    /*
     * Request handling of a ledger shard (added in L062).
     * The worker threads of a WorkerPool call it at the same time.
     * Each request runs in one BEGIN IMMEDIATE transaction on a database connection of the pool.
     * The transaction holds the idempotency check, the operation, the entry with its audit record and the response.
     * Requests outside the replay window are refused with STALE_REQUEST before anything else.
     * A secured worker takes the role and the binding of a request from the ZAP user id.
     * Clients need a session token for everything but a login.
     * Holds, credits, settlements and reversals need the clearing role, audit ranges the auditor role.
     * The idempotency scope is the ZAP user id, or the insecure scope of the lab mode.
     * A full database (SQLITE_FULL) turns the worker read-only, writes get STORAGE_FULL and reads still work.
     * The maintain function probes the database until it takes writes again.
     */
    explicit LedgerWorker(const Clock::Clock &clock, const LedgerWorkerOptions &ledgerWorkerOptions);
    ~LedgerWorker() final;

    // delete copy constructor and copy assignment operator
    LedgerWorker(const LedgerWorker &) = delete;
    LedgerWorker &operator=(const LedgerWorker &) = delete;

    // delete move constructor and move assignment operator
    LedgerWorker(LedgerWorker &&) = delete;
    LedgerWorker &operator=(LedgerWorker &&) = delete;

public:
    /*
     * Open the database connections, false with a warning when one fails.
     */
    [[nodiscard]] bool open();

    /*
     * Close the database connections after the worker threads ended.
     */
    void close();

    /*
     * Answer one request with an envelope of the same request id, or refuse it with a message status.
     * A request type outside the ledger range or a body that does not decode is refused, never crashes the worker.
     */
    [[nodiscard]] Definitions::MessageStatusType onReceivedRequest(
        const netcom::ServerHandler::PeerRequest &peerRequest, std::vector<uint8_t> &response) final;

    /*
     * Maintain the worker: prune old stored responses and logins, and probe a full database.
     */
    void maintain();

public:
    /*
     * Get the name of the shard.
     */
    [[nodiscard]] std::string getShardName() const;

    /*
     * Get the number of handled requests.
     */
    [[nodiscard]] uint64_t getRequestCount() const;

    /*
     * Get the number of requests that posted an entry.
     */
    [[nodiscard]] uint64_t getPostedCount() const;

    /*
     * Get the number of requests that were answered from a stored response.
     */
    [[nodiscard]] uint64_t getReplayedCount() const;

    /*
     * Get the number of requests that were refused for their sent time.
     */
    [[nodiscard]] uint64_t getStaleCount() const;

    /*
     * Get the number of requests that were refused for their session or role.
     */
    [[nodiscard]] uint64_t getUnauthorisedCount() const;

    /*
     * Get the number of requests whose body did not decode.
     */
    [[nodiscard]] uint64_t getMalformedCount() const;

    /*
     * Get whether the database is full and the worker takes no writes.
     */
    [[nodiscard]] bool getStorageFull() const;

private:
    /*
     * Take a database connection of the pool, waiting while every connection is in use.
     */
    [[nodiscard]] LedgerDatabase::LedgerDatabase &acquireDatabase();

    /*
     * Give a database connection back to the pool.
     */
    void releaseDatabase(LedgerDatabase::LedgerDatabase &ledgerDatabase);

private:
    const Clock::Clock &clock;                                // reference for clock
    const LedgerWorkerOptions ledgerWorkerOptions;            // options of the worker
    std::unique_ptr<SessionTable::SessionTable> sessionTable; // sessions of a secured worker
    mutable std::mutex poolMutex;                             // lock of the connection pool
    std::condition_variable poolCondition;                    // signal of a returned connection
    std::vector<std::unique_ptr<LedgerDatabase::LedgerDatabase>> databases; // every database connection
    std::vector<LedgerDatabase::LedgerDatabase *> freeDatabases; // connections not in use
    std::atomic<uint64_t> requestCount;                          // handled requests
    std::atomic<uint64_t> postedCount;                           // requests that posted an entry
    std::atomic<uint64_t> replayedCount;                         // answers from a stored response
    std::atomic<uint64_t> staleCount;              // requests outside the replay window
    std::atomic<uint64_t> unauthorisedCount;       // requests refused for session or role
    std::atomic<uint64_t> malformedCount;          // bodies that did not decode
    std::atomic<bool> storageFull;                 // database refused a write with SQLITE_FULL
    std::chrono::milliseconds lastMaintenanceTime; // steady time of the last pruning
    std::chrono::milliseconds lastProbeTime;       // steady time of the last write probe
};

} // namespace netcom::LedgerWorker

#endif // NETCOM_LEDGER_WORKER_H
