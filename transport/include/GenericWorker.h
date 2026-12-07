#ifndef NETCOM_GENERIC_WORKER_H
#define NETCOM_GENERIC_WORKER_H

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>

#include "../../core/include/Clock.h"
#include "../include/Context.h"
#include "../include/Reactor.h"
#include "../include/ReactorHandler.h"
#include "../include/ThreadPipe.h"

namespace netcom::GenericWorker {

class GenericWorker : public ReactorHandler::ReactorHandler
{
public:
    /*
     * Base of a thread that owns sockets and runs a reactor over them.
     * The thread opens the sockets of the worker, so every socket of it stays in one thread.
     * The owner end of the thread pipe belongs to the thread that calls start, which also calls stop.
     */
    explicit GenericWorker(Context::Context &context,
                           const Clock::Clock &clock,
                           std::string_view name);
    ~GenericWorker() override;

    // delete copy constructor and copy assignment operator
    GenericWorker(const GenericWorker &) = delete;
    GenericWorker &operator=(const GenericWorker &) = delete;

    // delete move constructor and move assignment operator
    GenericWorker(GenericWorker &&) = delete;
    GenericWorker &operator=(GenericWorker &&) = delete;

public:
    /*
     * Start the thread and wait until it opened its sockets.
     * Get false when the worker runs already or a socket of it failed to open, the thread is joined then.
     */
    [[nodiscard]] bool start();

    /*
     * Send STOP through the thread pipe and join the thread.
     */
    virtual void stop();

public:
    /*
     * Get whether the thread runs.
     */
    [[nodiscard]] bool getRunning() const;

    /*
     * Get the name of the worker that its thread logs with.
     */
    [[nodiscard]] std::string getName() const;

protected:
    /*
     * Open the sockets of the worker in its thread and add them to the reactor.
     * Get false when a socket failed to open, start returns false then.
     */
    [[nodiscard]] virtual bool openSockets(Reactor::Reactor &reactor) = 0;

    /*
     * Close the sockets of the worker in its thread after its loop ended.
     */
    virtual void closeSockets() = 0;

    /*
     * Run the loop of the worker in its thread, the reactor by default.
     */
    virtual void runLoop(Reactor::Reactor &reactor);

    /*
     * Join the thread and free it.
     */
    void cleanUp();

    /*
     * Get the context that the sockets of the worker are created in.
     */
    [[nodiscard]] Context::Context &getContext() const;

    /*
     * Get the clock of the worker.
     */
    [[nodiscard]] const Clock::Clock &getClock() const;

private:
    /*
     * Open the sockets, report the start, run the loop and close the sockets, the body of the thread.
     */
    void runThread();

    /*
     * Report the result of the start to the thread that waits in start.
     */
    void setStarted(bool started);

private:
    Context::Context &context;                 // reference for context
    const Clock::Clock &clock;                 // reference for clock
    const std::string name;                    // name of the worker in the log lines
    ThreadPipe::ThreadPipe ownerPipe;          // thread pipe end of the owner thread
    ThreadPipe::ThreadPipe workerPipe;         // thread pipe end of the worker thread
    std::unique_ptr<std::thread> workerThread; // thread of the worker
    std::atomic<bool> running;                 // thread runs
    std::mutex startMutex;                     // lock of the start report
    std::condition_variable startCondition;    // signal of the start report
    bool startReported;                        // thread reported the result of the start
    bool started;                              // thread opened its sockets
};

} // namespace netcom::GenericWorker

#endif // NETCOM_GENERIC_WORKER_H
