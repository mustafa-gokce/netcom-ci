#include "../include/ControlClient.h"

namespace netcom::ControlClient {

ControlClient::ControlClient(Context::Context &context,
                             const Clock::Clock &clock,
                             const std::string_view name)
    : clock(clock)
    , socket(context, Definitions::SocketType::DEALER, name)
    , endpoint()
    , nextRequestId(1)
{
    // NETCOM_STUB
}

ControlClient::~ControlClient()
{
    // NETCOM_STUB
}

Definitions::SocketStatusType ControlClient::open([[maybe_unused]] const std::string &endpoint)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::RequestStatusType ControlClient::sendControlRequest(
    [[maybe_unused]] const ControlMessages::ControlCommandType controlCommandType,
    [[maybe_unused]] ControlMessages::ControlResponse &controlResponse,
    [[maybe_unused]] const std::chrono::milliseconds timeout)
{
    // NETCOM_STUB
    return Definitions::RequestStatusType::UNKNOWN;
}

void ControlClient::close()
{
    // NETCOM_STUB
}

std::string ControlClient::getEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

} // namespace netcom::ControlClient
