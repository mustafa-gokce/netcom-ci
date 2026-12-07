#ifndef NETCOM_THREAD_PIPE_H
#define NETCOM_THREAD_PIPE_H

#include <string>
#include <string_view>

#include "../../core/include/Definitions.h"
#include "../include/Context.h"
#include "../include/Socket.h"

namespace netcom::ThreadPipe {

class ThreadPipe final
{
public:
    /*
     * One end of an inproc PAIR between two threads that carries thread commands.
     * Each end is a ThreadPipe of its own, opened in the thread that uses it, one end binds and the other connects.
     * Connecting before binding works on inproc since libzmq 4.0.0, so the ends may open in any order.
     */
    explicit ThreadPipe(Context::Context &context, std::string_view endpoint, bool bound);
    ~ThreadPipe();

    // delete copy constructor and copy assignment operator
    ThreadPipe(const ThreadPipe &) = delete;
    ThreadPipe &operator=(const ThreadPipe &) = delete;

    // delete move constructor and move assignment operator
    ThreadPipe(ThreadPipe &&) = delete;
    ThreadPipe &operator=(ThreadPipe &&) = delete;

public:
    /*
     * Open the end in the calling thread and bind or connect it.
     */
    [[nodiscard]] Definitions::SocketStatusType open();

    /*
     * Send a command of one frame to the other end.
     */
    [[nodiscard]] Definitions::SocketStatusType sendCommand(
        Definitions::ThreadCommandType threadCommandType);

    /*
     * Receive the next command from the other end, a frame that holds no known command is UNKNOWN.
     */
    [[nodiscard]] Definitions::SocketStatusType receiveCommand(
        Definitions::ThreadCommandType &threadCommandType, bool nonBlocking);

    /*
     * Close the end.
     */
    void close();

public:
    /*
     * Get the socket of the end, so that a reactor can watch it.
     */
    [[nodiscard]] Socket::Socket &getSocket();

    /*
     * Get the inproc endpoint of the pipe.
     */
    [[nodiscard]] std::string getEndpoint() const;

    /*
     * Get whether the end binds.
     */
    [[nodiscard]] bool getBound() const;

private:
    const std::string endpoint; // inproc endpoint of the pipe
    const bool bound;           // end binds, the other end connects
    Socket::Socket socket;      // PAIR socket of the end
};

} // namespace netcom::ThreadPipe

#endif // NETCOM_THREAD_PIPE_H
