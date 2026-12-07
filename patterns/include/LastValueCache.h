#ifndef NETCOM_LAST_VALUE_CACHE_H
#define NETCOM_LAST_VALUE_CACHE_H

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <map>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#include <zmq.hpp>

#include "../../core/include/Clock.h"
#include "../../transport/include/Context.h"
#include "../../transport/include/GenericWorker.h"
#include "../../transport/include/Reactor.h"
#include "../../transport/include/Socket.h"

namespace netcom::LastValueCache {

class LastValueCache final : public GenericWorker::GenericWorker
{
public:
    /*
     * Last value cache on the stable API in a thread of its own (added in L086).
     * It connects an XSUB to the publisher upstream and binds an XPUB for the subscribers downstream.
     * The XPUB runs with XPUB_VERBOSE and XPUB_MANUAL, the draft XPUB_MANUAL_LAST_VALUE is not used.
     * A new subscription gets the newest publication of every matching topic before it goes upstream.
     * On the stable path every subscriber of the topic gets it again and its sequence tracker drops it.
     * The XSUB subscribes to every topic, so the cache holds the newest publication before a subscriber came.
     * A subscription is no authorisation, every peer of the downstream endpoint gets what matches its prefix.
     * The cache keeps the newest envelope of every topic of the two-frame form.
     * It forwards a publication of the single frame form without caching it.
     */
    explicit LastValueCache(Context::Context &context,
                            const Clock::Clock &clock,
                            std::string_view name,
                            const std::string &upstreamEndpoint,
                            const std::string &downstreamEndpoint);
    ~LastValueCache() final;

    // delete copy constructor and copy assignment operator
    LastValueCache(const LastValueCache &) = delete;
    LastValueCache &operator=(const LastValueCache &) = delete;

    // delete move constructor and move assignment operator
    LastValueCache(LastValueCache &&) = delete;
    LastValueCache &operator=(LastValueCache &&) = delete;

public:
    /*
     * Get the bound downstream endpoint with the port of the system, empty before the start.
     */
    [[nodiscard]] std::string getDownstreamEndpoint() const;

    /*
     * Get the number of cached topics.
     */
    [[nodiscard]] size_t getTopicCount() const;

    /*
     * Get the number of cached publications sent to new subscriptions.
     */
    [[nodiscard]] uint64_t getReplayCount() const;

protected:
    /*
     * Open the XSUB and the XPUB in the thread of the cache.
     */
    [[nodiscard]] bool openSockets(Reactor::Reactor &reactor) final;

    /*
     * Close the sockets in the thread of the cache.
     */
    void closeSockets() final;

    /*
     * Cache and forward a publication of the upstream or replay and forward a subscription of the downstream.
     */
    void onReceivedMessage(size_t socketIndex, std::vector<zmq::message_t> &frames) final;

    /*
     * Check the timers, the cache has none.
     */
    void maintain(std::chrono::milliseconds currentTime) final;

private:
    const std::string upstreamEndpoint;                        // endpoint of the publisher
    const std::string downstreamEndpoint;                      // endpoint of the subscribers
    Socket::Socket upstreamSocket;                             // XSUB socket to the publisher
    Socket::Socket downstreamSocket;                           // XPUB socket of the subscribers
    std::map<std::string, std::vector<uint8_t>> lastEnvelopes; // newest envelope of every topic
    size_t upstreamIndex;                                      // reactor index of the upstream
    size_t downstreamIndex;                                    // reactor index of the downstream
    mutable std::mutex endpointMutex;                          // lock of the endpoint and the count
    std::string boundDownstreamEndpoint;                       // bound downstream endpoint
    size_t topicCount;                                         // cached topics
    std::atomic<uint64_t> replayCount;                         // cached publications sent
};

} // namespace netcom::LastValueCache

#endif // NETCOM_LAST_VALUE_CACHE_H
