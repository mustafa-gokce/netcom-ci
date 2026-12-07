#include "../include/Reactor.h"

namespace netcom::Reactor {

Reactor::Reactor(ReactorHandler::ReactorHandler &reactorHandler, const Clock::Clock &clock)
    : reactorHandler(reactorHandler)
    , clock(clock)
    , poller()
    , sockets()
    , threadPipe(nullptr)
    , threadPipeIndex(0)
    , running(false)
{
    // NETCOM_STUB
}

Reactor::~Reactor()
{
    // NETCOM_STUB
}

size_t Reactor::addSocket([[maybe_unused]] Socket::Socket &socket)
{
    // NETCOM_STUB
    return 0;
}

void Reactor::addThreadPipe([[maybe_unused]] ThreadPipe::ThreadPipe &threadPipe)
{
    // NETCOM_STUB
}

Poller::PollStatusType Reactor::runOnce([[maybe_unused]] const std::chrono::milliseconds timeout)
{
    // NETCOM_STUB
    return Poller::PollStatusType::UNKNOWN;
}

void Reactor::run()
{
    // NETCOM_STUB
}

void Reactor::stop()
{
    // NETCOM_STUB
}

bool Reactor::getRunning() const
{
    // NETCOM_STUB
    return false;
}

size_t Reactor::getSocketCount() const
{
    // NETCOM_STUB
    return 0;
}

void Reactor::receiveMessages([[maybe_unused]] const size_t socketIndex)
{
    // NETCOM_STUB
}

void Reactor::receiveCommands()
{
    // NETCOM_STUB
}

} // namespace netcom::Reactor
