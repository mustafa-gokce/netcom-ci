#ifndef NETCOM_SOCKET_H
#define NETCOM_SOCKET_H

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include <zmq.hpp>

#include "../../core/include/Definitions.h"
#include "../include/Context.h"
#include "../include/SocketOptions.h"

namespace netcom::Socket {

/*
 * Get a property of the connection that delivered a received frame, such as the User-Id of ZAP.
 * Get an empty text when the connection has no such property.
 */
[[nodiscard]] std::string getMessageProperty(const zmq::message_t &frame, std::string_view property);

class Socket final
{
public:
    /*
     * Socket of one thread and the only place where netcom catches zmq::error_t.
     * The socket is created in open() in the thread that becomes its owner.
     * Every call from another thread is refused with WRONG_THREAD.
     * Every failure is a status and one warning that names the socket, nothing throws past it.
     */
    explicit Socket(Context::Context &context,
                    Definitions::SocketType socketType,
                    std::string_view name);
    ~Socket();

    // delete copy constructor and copy assignment operator
    Socket(const Socket &) = delete;
    Socket &operator=(const Socket &) = delete;

    // delete move constructor and move assignment operator
    Socket(Socket &&) = delete;
    Socket &operator=(Socket &&) = delete;

public:
    /*
     * Create the socket in the calling thread, which becomes its owner, and apply the options.
     * Close an open socket first, so a client can reopen its socket after repeated timeouts.
     */
    [[nodiscard]] Definitions::SocketStatusType open(
        const SocketOptions::SocketOptions &socketOptions = SocketOptions::SocketOptions());

    /*
     * Bind the socket to an endpoint, the system picks the port of a TCP wildcard endpoint.
     */
    [[nodiscard]] Definitions::SocketStatusType bind(const std::string &endpoint);

    /*
     * Connect the socket to an endpoint, libzmq makes and retries the connection in the background.
     */
    [[nodiscard]] Definitions::SocketStatusType connect(const std::string &endpoint);

    /*
     * Unbind the socket from an endpoint that it was bound to.
     */
    [[nodiscard]] Definitions::SocketStatusType unbind(const std::string &endpoint);

    /*
     * Disconnect the socket from an endpoint that it was connected to.
     */
    [[nodiscard]] Definitions::SocketStatusType disconnect(const std::string &endpoint);

    /*
     * Subscribe a SUB socket to the messages whose first frame starts with the prefix bytes.
     * An empty prefix subscribes to every message, an XPUB in manual mode applies a subscription with it.
     */
    [[nodiscard]] Definitions::SocketStatusType subscribe(std::string_view prefix);

    /*
     * Unsubscribe a SUB socket or a manual XPUB from a prefix.
     */
    [[nodiscard]] Definitions::SocketStatusType unsubscribe(std::string_view prefix);

    /*
     * Send the frames as one multipart message, all of them or none.
     * More frames than the maximum frame count of Settings are refused with TOO_MANY_FRAMES.
     * A non-blocking send returns WOULD_BLOCK where a blocking one would wait.
     * The frames of a sent message are empty after the call.
     */
    [[nodiscard]] Definitions::SocketStatusType send(std::vector<zmq::message_t> &frames,
                                                     bool nonBlocking);

    /*
     * Receive every frame of the next message into the frames, which are cleared first.
     * A message above the maximum frame count of Settings is dropped whole with TOO_MANY_FRAMES.
     * A non-blocking receive returns WOULD_BLOCK when no message is waiting.
     */
    [[nodiscard]] Definitions::SocketStatusType receive(std::vector<zmq::message_t> &frames,
                                                        bool nonBlocking);

    /*
     * Close the socket, its linger timeout decides what happens to unsent messages.
     */
    void close();

public:
    /*
     * Get whether the socket is open.
     */
    [[nodiscard]] bool getOpened() const;

    /*
     * Get the type of the socket.
     */
    [[nodiscard]] Definitions::SocketType getSocketType() const;

    /*
     * Get the name of the socket that its log lines carry.
     */
    [[nodiscard]] std::string getName() const;

    /*
     * Get the endpoint that the socket was last bound or connected to, with the port of the system.
     * Get an empty text when the socket is not open or not bound or connected yet.
     */
    [[nodiscard]] std::string getLastEndpoint() const;

    /*
     * Get the libzmq handle for the C API calls of Poller, Monitor and Proxy, null when not open.
     */
    void *getHandle() const;

    /*
     * Get the number of messages that the socket received.
     */
    [[nodiscard]] uint64_t getIncomingMessageCounter() const;

    /*
     * Get the number of messages that the socket sent.
     */
    [[nodiscard]] uint64_t getOutgoingMessageCounter() const;

private:
    /*
     * Get whether the calling thread owns the socket, warn the user when it does not.
     */
    [[nodiscard]] bool getCalledInOwnerThread() const;

    /*
     * Apply the options to the created socket.
     */
    [[nodiscard]] Definitions::SocketStatusType applyOptions(
        const SocketOptions::SocketOptions &socketOptions);

private:
    Context::Context &context;                // reference for context
    const Definitions::SocketType socketType; // type of the socket
    const std::string name;                   // name of the socket in the log lines
    std::unique_ptr<zmq::socket_t> socket;    // socket, recreated by open
    std::thread::id ownerThreadId;            // thread that opened the socket
    uint64_t incomingMessageCounter;          // received messages
    uint64_t outgoingMessageCounter;          // sent messages
};

} // namespace netcom::Socket

#endif // NETCOM_SOCKET_H
