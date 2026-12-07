#ifndef NETCOM_REACTOR_H
#define NETCOM_REACTOR_H

#include <chrono>
#include <cstddef>
#include <vector>

#include "../../core/include/Clock.h"
#include "../include/Poller.h"
#include "../include/ReactorHandler.h"
#include "../include/Socket.h"
#include "../include/ThreadPipe.h"

namespace netcom::Reactor {

class Reactor final
{
public:
    /*
     * Single-thread event loop of a socket owner.
     * While it runs it polls its sockets for the poll period of Settings and hands every message to the handler.
     * After every poll it calls maintain with the time of the clock.
     * It stops on stop, on a STOP command of its thread pipe, when the process stop flag clears or the context terminates.
     */
    explicit Reactor(ReactorHandler::ReactorHandler &reactorHandler, const Clock::Clock &clock);
    ~Reactor();

    // delete copy constructor and copy assignment operator
    Reactor(const Reactor &) = delete;
    Reactor &operator=(const Reactor &) = delete;

    // delete move constructor and move assignment operator
    Reactor(Reactor &&) = delete;
    Reactor &operator=(Reactor &&) = delete;

public:
    /*
     * Add a socket to watch for received messages and get the index that the handler receives with them.
     */
    [[nodiscard]] size_t addSocket(Socket::Socket &socket);

    /*
     * Watch a thread pipe for commands, STOP stops the reactor and STATUS is answered with STATUS.
     */
    void addThreadPipe(ThreadPipe::ThreadPipe &threadPipe);

    /*
     * Poll once up to the timeout, hand the received messages to the handler and call maintain.
     */
    [[nodiscard]] Poller::PollStatusType runOnce(std::chrono::milliseconds timeout);

    /*
     * Run the loop in the calling thread until the reactor stops.
     */
    void run();

    /*
     * Stop the loop after the current poll, called by the handler in the thread of the reactor.
     */
    void stop();

public:
    /*
     * Get whether the loop runs.
     */
    [[nodiscard]] bool getRunning() const;

    /*
     * Get the number of watched sockets, the thread pipe included.
     */
    [[nodiscard]] size_t getSocketCount() const;

private:
    /*
     * Receive every waiting message of a readable socket and hand it to the handler.
     */
    void receiveMessages(size_t socketIndex);

    /*
     * Receive every waiting command of the thread pipe and act on it.
     */
    void receiveCommands();

private:
    ReactorHandler::ReactorHandler &reactorHandler; // reference for reactor handler
    const Clock::Clock &clock;                      // reference for clock
    Poller::Poller poller;                          // poller of the watched sockets
    std::vector<Socket::Socket *> sockets;          // watched sockets in the order of their indexes
    ThreadPipe::ThreadPipe *threadPipe;             // watched thread pipe, null for none
    size_t threadPipeIndex;                         // poller index of the thread pipe
    bool running;                                   // loop runs
};

} // namespace netcom::Reactor

#endif // NETCOM_REACTOR_H
