#include "../include/RequestClient.h"

namespace netcom::RequestClient {

RequestClient::RequestClient(Context::Context &context,
                             const Clock::Clock &clock,
                             RequestHandler::RequestHandler &requestHandler,
                             const std::string_view name,
                             const std::vector<std::string> &endpoints,
                             const uint32_t seed)
    : clock(clock)
    , requestHandler(requestHandler)
    , endpoints(endpoints)
    , retryPolicy(seed)
    , socket(context, Definitions::SocketType::DEALER, name)
    , socketOptions()
    , pendingRequests()
    , endpointIndex(0)
    , nextRequestId(1)
    , reopenCount(0)
{
    // NETCOM_STUB
}

RequestClient::~RequestClient()
{
    // NETCOM_STUB
}

Definitions::SocketStatusType RequestClient::open(
    [[maybe_unused]] const SocketOptions::SocketOptions &socketOptions)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::RequestStatusType RequestClient::sendRequest(
    [[maybe_unused]] const uint16_t messageType,
    [[maybe_unused]] const std::vector<uint8_t> &body,
    [[maybe_unused]] uint64_t &requestId)
{
    // NETCOM_STUB
    return Definitions::RequestStatusType::UNKNOWN;
}

bool RequestClient::cancelRequest([[maybe_unused]] const uint64_t requestId)
{
    // NETCOM_STUB
    return false;
}

Definitions::MessageStatusType RequestClient::onReceivedMessage(
    [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

void RequestClient::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void RequestClient::close()
{
    // NETCOM_STUB
}

Socket::Socket &RequestClient::getSocket()
{
    // NETCOM_STUB
    return this->socket;
}

std::string RequestClient::getEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

size_t RequestClient::getPendingCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t RequestClient::getReopenCount() const
{
    // NETCOM_STUB
    return 0;
}

Definitions::SocketStatusType RequestClient::reopen()
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

bool RequestClient::sendPendingRequest([[maybe_unused]] const uint64_t requestId,
                                       [[maybe_unused]] PendingRequest &pendingRequest)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::RequestClient
