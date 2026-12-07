#include "../include/ThreadPipe.h"

namespace netcom::ThreadPipe {

ThreadPipe::ThreadPipe(Context::Context &context, const std::string_view endpoint, const bool bound)
    : endpoint(endpoint)
    , bound(bound)
    , socket(context, Definitions::SocketType::PAIR, endpoint)
{
    // NETCOM_STUB
}

ThreadPipe::~ThreadPipe()
{
    // NETCOM_STUB
}

Definitions::SocketStatusType ThreadPipe::open()
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType ThreadPipe::sendCommand(
    [[maybe_unused]] const Definitions::ThreadCommandType threadCommandType)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType ThreadPipe::receiveCommand(
    [[maybe_unused]] Definitions::ThreadCommandType &threadCommandType,
    [[maybe_unused]] const bool nonBlocking)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

void ThreadPipe::close()
{
    // NETCOM_STUB
}

Socket::Socket &ThreadPipe::getSocket()
{
    // NETCOM_STUB
    return this->socket;
}

std::string ThreadPipe::getEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

bool ThreadPipe::getBound() const
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::ThreadPipe
