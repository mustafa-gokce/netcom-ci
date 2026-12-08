#ifndef NETCOM_AUDIT_FOLLOWER_H
#define NETCOM_AUDIT_FOLLOWER_H

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include <zmq.hpp>

#include "../../../core/include/Clock.h"
#include "../../../message/include/Envelope.h"
#include "../../../message/include/MessageJournal.h"
#include "../../../patterns/include/RequestClient.h"
#include "../../../patterns/include/Subscriber.h"
#include "../../../patterns/include/SubscriberHandler.h"
#include "../../../transport/include/Context.h"
#include "../../../transport/include/GenericWorker.h"
#include "../../../transport/include/Reactor.h"
#include "../include/AuditChain.h"
#include "../include/LedgerMessages.h"
#include "../include/ResponseCollector.h"

namespace netcom::AuditFollower {

/*
 * Options of an audit follower.
 */
struct AuditFollowerOptions
{
    std::vector<std::string> followEndpoints; // audit feed of every shard, by shard index
    std::vector<std::vector<std::string>>
        serverEndpoints;       // request endpoints of every shard for the gap fill
    std::string storePath;     // journal file of the verified records
    bool secured = true;       // CURVE client with the key pair of the key name
    std::string keyDirectory;  // directory of the key files
    std::string keyName;       // name of the key pair of the auditor
    std::string serverKeyName; // name of the public key of the servers
    uint32_t seed = 0;         // seed of the retry jitter
};

class AuditFollower final : public GenericWorker::GenericWorker,
                            public SubscriberHandler::SubscriberHandler
{
public:
    /*
     * Auditor that follows the audit feeds of the shards and keeps every record in one journal (added in L066).
     * Every record is verified against the chain of its shard before it is stored, so each chain is in order.
     * A record after a gap waits while an audit range request fills the gap from the outbox of the shard.
     * An audit head newer than the chain also starts a range request, so a lost tail is caught.
     * At the start the store is read and verified, the chains resume at their heads and catch up by range requests.
     * A broken chain is reported and stops the following of that shard; it is never stored.
     */
    explicit AuditFollower(Context::Context &context,
                           const Clock::Clock &clock,
                           const AuditFollowerOptions &auditFollowerOptions);
    ~AuditFollower() final;

    // delete copy constructor and copy assignment operator
    AuditFollower(const AuditFollower &) = delete;
    AuditFollower &operator=(const AuditFollower &) = delete;

    // delete move constructor and move assignment operator
    AuditFollower(AuditFollower &&) = delete;
    AuditFollower &operator=(AuditFollower &&) = delete;

public:
    /*
     * Listen for a publication of an audit feed: a sealed record or an audit head.
     */
    void onReceivedPublication(const std::string &topic, const Envelope::Envelope &envelope) final;

    /*
     * Listen for a gap in the publications of a feed.
     */
    void onReceivedGap(const std::string &topic, uint64_t firstMissing, uint64_t lastMissing) final;

public:
    /*
     * Get the sequence of the newest stored record of a shard.
     */
    [[nodiscard]] uint64_t getHeadSequence(size_t shardIndex) const;

    /*
     * Get the number of stored records of every shard together.
     */
    [[nodiscard]] uint64_t getStoredCount() const;

    /*
     * Get the number of records that came through range requests.
     */
    [[nodiscard]] uint64_t getFilledCount() const;

    /*
     * Get the number of shards whose chain broke.
     */
    [[nodiscard]] uint64_t getBrokenCount() const;

protected:
    /*
     * Read and verify the store, then open the subscribers and the request clients in the thread of the worker.
     */
    [[nodiscard]] bool openSockets(Reactor::Reactor &reactor) final;

    /*
     * Close the sockets and the store.
     */
    void closeSockets() final;

    /*
     * Listen for a message of a subscriber or of a request client.
     */
    void onReceivedMessage(size_t socketIndex, std::vector<zmq::message_t> &frames) final;

    /*
     * Maintain the follower: retries of the range requests and the store flush.
     */
    void maintain(std::chrono::milliseconds currentTime) final;

private:
    const AuditFollowerOptions auditFollowerOptions;            // options of the follower
    std::unique_ptr<MessageJournal::MessageJournal> auditStore; // journal of the verified records
    std::vector<std::unique_ptr<AuditChain::AuditChain>> auditChains; // chain of every shard
    std::vector<std::unique_ptr<Subscriber::Subscriber>> subscribers; // subscriber of every feed
    std::vector<std::unique_ptr<ResponseCollector::ResponseCollector>>
        rangeCollectors; // handler of every range client
    std::vector<std::unique_ptr<RequestClient::RequestClient>>
        rangeClients; // range request client of every shard
    std::vector<std::map<uint64_t, LedgerMessages::AuditRecord>>
        waitingRecords;                               // records after a gap by sequence
    std::vector<size_t> socketShardIndexes;           // shard of every reactor socket index
    std::vector<std::atomic<uint64_t>> headSequences; // head of every shard for other threads
    std::atomic<uint64_t> storedCount;                // stored records
    std::atomic<uint64_t> filledCount;                // records of range responses
    std::atomic<uint64_t> brokenCount;                // shards with a broken chain
};

} // namespace netcom::AuditFollower

#endif // NETCOM_AUDIT_FOLLOWER_H
