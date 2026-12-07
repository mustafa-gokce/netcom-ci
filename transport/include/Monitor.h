#ifndef NETCOM_MONITOR_H
#define NETCOM_MONITOR_H

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include <zmq.hpp>

#include "../include/Context.h"
#include "../include/MonitorHandler.h"
#include "../include/Socket.h"

namespace netcom::Monitor {

/*
 * Read the two frames of a monitor event: a 16-bit event id and a 32-bit value in the first, the endpoint in the second.
 * Get false when the frames do not hold an event.
 */
[[nodiscard]] bool readSocketEvent(const std::vector<zmq::message_t> &frames,
                                   MonitorHandler::SocketEvent &socketEvent);

class Monitor final
{
public:
    /*
     * Monitor of one socket that receives its events on an inproc PAIR in the thread of the socket.
     * Add the socket of the monitor to the reactor of that thread and hand its messages to onReceivedMessage.
     */
    explicit Monitor(Context::Context &context,
                     MonitorHandler::MonitorHandler &monitorHandler,
                     std::string_view name);
    ~Monitor();

    // delete copy constructor and copy assignment operator
    Monitor(const Monitor &) = delete;
    Monitor &operator=(const Monitor &) = delete;

    // delete move constructor and move assignment operator
    Monitor(Monitor &&) = delete;
    Monitor &operator=(Monitor &&) = delete;

public:
    /*
     * Start the monitor of an open socket for the events of the mask and connect the PAIR that receives them.
     * The mask holds the bits of SocketEventType, every event by default.
     */
    [[nodiscard]] bool open(Socket::Socket &socket, uint16_t eventMask = 0xFFFF);

    /*
     * Decode a message of the monitor socket and notify the handler about its event.
     * Get false when the message holds no event.
     */
    [[nodiscard]] bool onReceivedMessage(const std::vector<zmq::message_t> &frames);

    /*
     * Stop the monitor of the socket and close the PAIR.
     */
    void close();

public:
    /*
     * Get the PAIR socket that receives the events.
     */
    [[nodiscard]] Socket::Socket &getSocket();

    /*
     * Get the inproc endpoint of the events.
     */
    [[nodiscard]] std::string getEndpoint() const;

    /*
     * Get the number of events that the monitor received.
     */
    [[nodiscard]] uint64_t getSocketEventCounter() const;

private:
    MonitorHandler::MonitorHandler &monitorHandler; // reference for monitor handler
    const std::string endpoint;                     // inproc endpoint of the events
    Socket::Socket eventSocket;                     // PAIR socket that receives the events
    void *monitoredHandle;                          // handle of the monitored socket
    uint64_t socketEventCounter;                    // received events
};

} // namespace netcom::Monitor

#endif // NETCOM_MONITOR_H
