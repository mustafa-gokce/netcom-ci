#ifndef NETCOM_LEGACY_GATEWAY_H
#define NETCOM_LEGACY_GATEWAY_H

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#include <zmq.hpp>

#include "../../../core/include/Clock.h"
#include "../../../core/include/RateLimiter.h"
#include "../../../patterns/include/Publisher.h"
#include "../../../transport/include/Context.h"
#include "../../../transport/include/GenericWorker.h"
#include "../../../transport/include/Reactor.h"
#include "../../../transport/include/Socket.h"
#include "../../../transport/include/SocketOptions.h"
#include "../include/FleetMessages.h"
#include "../include/LegacyFrameDecoder.h"

namespace netcom::LegacyGateway {

/*
 * State of one legacy connection.
 */
struct LegacyConnection
{
    std::unique_ptr<LegacyFrameDecoder::LegacyFrameDecoder> frameDecoder; // reassembly of its frames
    std::unique_ptr<RateLimiter::RateLimiter> rateLimiter; // frames that it may still send
    std::string deviceName; // device of its first sample, the only one that it may send
    std::chrono::milliseconds lastSeenTime
        = std::chrono::milliseconds::zero(); // steady time of its last bytes
    std::chrono::milliseconds nextBatchTime
        = std::chrono::milliseconds::zero();              // steady time of its next durable batch
    std::vector<FleetMessages::SampleValue> batchSamples; // samples that wait for the next batch
    uint64_t batchSequence = 0;                           // sequence of its last batch
};

/*
 * Counters of the legacy gateway, readable from another thread.
 */
struct GatewayStatistics
{
    size_t connectionCount = 0;    // open legacy connections
    uint64_t acceptedCount = 0;    // connections accepted
    uint64_t refusedCount = 0;     // connections refused at the maximum connection count
    uint64_t frameCount = 0;       // frames decoded
    uint64_t sampleCount = 0;      // samples published
    uint64_t batchCount = 0;       // batches pushed
    uint64_t crcErrorCount = 0;    // frames that failed their CRC32
    uint64_t skippedByteCount = 0; // bytes skipped to find a frame
    uint64_t abusiveCount = 0; // connections closed for a too large frame, a full buffer or a flood
    uint64_t impostorCount = 0; // connections closed for sending a second device
    uint64_t idleCount = 0;     // connections closed after the idle timeout
    uint64_t invalidCount = 0;  // frames of an unknown type or a sample that is not valid
};

class LegacyGateway final : public GenericWorker::GenericWorker
{
public:
    /*
     * A gateway for legacy TCP devices that do not speak ZMTP, on a STREAM socket.
     * Every connection is a routing id, and a zero-length frame announces a connection and its end.
     * The bytes of a connection are reassembled into legacy frames.
     * Every sample frame becomes a fleet sample on the live path and joins the durable batch of its device.
     * The wall time of a legacy sample is that of its arrival, flagged CLOCK_UNSYNCED: legacy devices have no clock.
     * A connection may send only the device of its first sample.
     * A frame above the maximum size, a full buffer, a flood or a second device closes it, and it is counted.
     * A connection silent for the idle timeout is closed, connections beyond the maximum are closed at once.
     */
    explicit LegacyGateway(Context::Context &context,
                           const Clock::Clock &clock,
                           std::string_view name,
                           const std::string &legacyEndpoint,
                           const std::string &liveEndpoint,
                           const std::string &durableEndpoint,
                           const SocketOptions::SocketOptions &upstreamSocketOptions);
    ~LegacyGateway() final;

    // delete copy constructor and copy assignment operator
    LegacyGateway(const LegacyGateway &) = delete;
    LegacyGateway &operator=(const LegacyGateway &) = delete;

    // delete move constructor and move assignment operator
    LegacyGateway(LegacyGateway &&) = delete;
    LegacyGateway &operator=(LegacyGateway &&) = delete;

public:
    /*
     * Get a copy of the counters, read under a lock.
     */
    [[nodiscard]] GatewayStatistics getGatewayStatistics() const;

    /*
     * Get the bound endpoint of the STREAM socket.
     */
    [[nodiscard]] std::string getLegacyEndpoint() const;

protected:
    /*
     * Bind the STREAM socket, connect the live PUB and the durable PUSH, in the thread of the gateway.
     */
    [[nodiscard]] bool openSockets(Reactor::Reactor &reactor) final;

    /*
     * Close the sockets.
     */
    void closeSockets() final;

    /*
     * Handle a connection, a disconnection or the bytes of a connection.
     */
    void onReceivedMessage(size_t socketIndex, std::vector<zmq::message_t> &frames) final;

    /*
     * Close the idle connections and push the due batches.
     */
    void maintain(std::chrono::milliseconds currentTime) final;

private:
    /*
     * Decode the frames of a connection and publish its samples, get false when the connection must be closed.
     */
    [[nodiscard]] bool handleBytes(LegacyConnection &legacyConnection,
                                   const uint8_t *data,
                                   size_t size,
                                   std::chrono::milliseconds currentTime);

    /*
     * Close a connection from the gateway side with a zero-length frame and forget it.
     */
    void closeConnection(const std::string &routingId);

private:
    const std::string legacyEndpoint;                          // endpoint of the STREAM socket
    const std::string liveEndpoint;                            // ingest XSUB of the proxy
    const std::string durableEndpoint;                         // durable PULL of the proxy
    const SocketOptions::SocketOptions upstreamSocketOptions;  // options of the PUB and the PUSH
    Socket::Socket streamSocket;                               // STREAM of the legacy devices
    std::unique_ptr<Publisher::Publisher> livePublisher;       // PUB of the live path
    Socket::Socket durableSocket;                              // PUSH of the durable path
    size_t streamIndex;                                        // reactor index of the STREAM socket
    std::map<std::string, LegacyConnection> legacyConnections; // connections by routing id
    mutable std::mutex statisticsMutex;  // lock of the counters and the endpoint
    GatewayStatistics gatewayStatistics; // counters
    std::string boundLegacyEndpoint;     // bound endpoint of the STREAM socket
};

} // namespace netcom::LegacyGateway

#endif // NETCOM_LEGACY_GATEWAY_H
