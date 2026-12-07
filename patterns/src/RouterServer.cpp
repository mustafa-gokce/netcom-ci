#include "../include/RouterServer.h"

namespace netcom::RouterServer {

RouterServer::RouterServer(Context::Context &context,
                           const Clock::Clock &clock,
                           ServerHandler::ServerHandler &serverHandler,
                           const std::string_view name)
    : clock(clock)
    , serverHandler(serverHandler)
    , socket(context, Definitions::SocketType::ROUTER, name)
    , peerStates()
    , requestCount(0)
    , rejectedCount(0)
    , unroutableCount(0)
{
    // NETCOM_STUB
}

RouterServer::~RouterServer()
{
    // NETCOM_STUB
}

Definitions::SocketStatusType RouterServer::open(
    [[maybe_unused]] const std::string &endpoint,
    [[maybe_unused]] const SocketOptions::SocketOptions &socketOptions)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::MessageStatusType RouterServer::onReceivedMessage(
    [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

Definitions::SocketStatusType RouterServer::sendResponse(
    [[maybe_unused]] const std::vector<uint8_t> &routingId,
    [[maybe_unused]] const std::vector<uint8_t> &response)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

void RouterServer::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void RouterServer::close()
{
    // NETCOM_STUB
}

Socket::Socket &RouterServer::getSocket()
{
    // NETCOM_STUB
    return this->socket;
}

std::string RouterServer::getEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

size_t RouterServer::getPeerCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t RouterServer::getRequestCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t RouterServer::getRejectedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t RouterServer::getUnroutableCount() const
{
    // NETCOM_STUB
    return 0;
}

Definitions::SocketStatusType RouterServer::sendErrorResponse(
    [[maybe_unused]] const std::vector<uint8_t> &routingId,
    [[maybe_unused]] const Definitions::MessageStatusType messageStatusType,
    [[maybe_unused]] const uint64_t requestId)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

} // namespace netcom::RouterServer
