#ifndef NETCOM_PUBLISHER_H
#define NETCOM_PUBLISHER_H

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include <zmq.hpp>

#include "../../core/include/Clock.h"
#include "../../core/include/Definitions.h"
#include "../../transport/include/Context.h"
#include "../../transport/include/Socket.h"
#include "../../transport/include/SocketOptions.h"

namespace netcom::Publisher {

class Publisher final
{
public:
    /*
     * PUB or XPUB that sends a topic frame and an envelope frame, the request id of the envelope is the topic sequence.
     * Every topic counts its own sequence from 1, so a subscriber of some topics sees no false gaps.
     * A conflated publisher sends one frame of topic, a zero byte and envelope.
     * Conflate keeps one single-part message per socket and not one per topic.
     */
    explicit Publisher(Context::Context &context,
                       const Clock::Clock &clock,
                       std::string_view name,
                       Definitions::SocketType socketType,
                       bool conflated);
    ~Publisher();

    // delete copy constructor and copy assignment operator
    Publisher(const Publisher &) = delete;
    Publisher &operator=(const Publisher &) = delete;

    // delete move constructor and move assignment operator
    Publisher(Publisher &&) = delete;
    Publisher &operator=(Publisher &&) = delete;

public:
    /*
     * Open the socket in the calling thread and bind it.
     */
    [[nodiscard]] Definitions::SocketStatusType open(
        const std::string &endpoint,
        const SocketOptions::SocketOptions &socketOptions = SocketOptions::SocketOptions());

    /*
     * Publish a message on a topic with the next sequence of the topic.
     * A topic that holds a zero byte is refused with WRONG_STATE on a conflated publisher.
     */
    [[nodiscard]] Definitions::SocketStatusType publish(const std::string &topic,
                                                        uint16_t messageType,
                                                        const std::vector<uint8_t> &body);

    /*
     * Count a subscription message of an XPUB, the first byte is 1 for subscribe and 0 for unsubscribe.
     */
    void onReceivedMessage(std::vector<zmq::message_t> &frames);

    /*
     * Close the socket.
     */
    void close();

public:
    /*
     * Get the socket, which the reactor of the owner watches for an XPUB.
     */
    [[nodiscard]] Socket::Socket &getSocket();

    /*
     * Get the bound endpoint with the port of the system.
     */
    [[nodiscard]] std::string getEndpoint() const;

    /*
     * Get the sequence of the last publication of a topic, zero before the first one.
     */
    [[nodiscard]] uint64_t getSequence(const std::string &topic) const;

    /*
     * Get the number of subscriptions that an XPUB received minus the unsubscriptions.
     */
    [[nodiscard]] uint64_t getSubscriptionCount() const;

private:
    const Clock::Clock &clock;                 // reference for clock
    const bool conflated;                      // one frame per publication
    Socket::Socket socket;                     // PUB or XPUB socket
    std::map<std::string, uint64_t> sequences; // sequence of the last publication of every topic
    uint64_t subscriptionCount;                // subscriptions minus unsubscriptions
};

} // namespace netcom::Publisher

#endif // NETCOM_PUBLISHER_H
