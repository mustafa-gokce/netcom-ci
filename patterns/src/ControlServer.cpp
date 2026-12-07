#include "../include/ControlServer.h"

namespace netcom::ControlServer {

ControlServer::ControlServer(Context::Context &context,
                             const Clock::Clock &clock,
                             ControlHandler::ControlHandler &controlHandler,
                             const std::string_view name)
    : clock(clock)
    , controlHandler(controlHandler)
    , socket(context, Definitions::SocketType::REP, name)
    , requestCount(0)
{
    // NETCOM_STUB
}

ControlServer::~ControlServer()
{
    // NETCOM_STUB
}

Definitions::SocketStatusType ControlServer::open([[maybe_unused]] const std::string &endpoint)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::MessageStatusType ControlServer::onReceivedMessage(
    [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

void ControlServer::close()
{
    // NETCOM_STUB
}

Socket::Socket &ControlServer::getSocket()
{
    // NETCOM_STUB
    return this->socket;
}

std::string ControlServer::getEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

uint64_t ControlServer::getRequestCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::ControlServer
