#include "../include/Publisher.h"

namespace netcom::Publisher {

Publisher::Publisher(Context::Context &context,
                     const Clock::Clock &clock,
                     const std::string_view name,
                     const Definitions::SocketType socketType,
                     const bool conflated)
    : clock(clock)
    , conflated(conflated)
    , socket(context, socketType, name)
    , sequences()
    , subscriptionCount(0)
{
    // NETCOM_STUB
}

Publisher::~Publisher()
{
    // NETCOM_STUB
}

Definitions::SocketStatusType Publisher::open(
    [[maybe_unused]] const std::string &endpoint,
    [[maybe_unused]] const SocketOptions::SocketOptions &socketOptions)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Publisher::publish([[maybe_unused]] const std::string &topic,
                                                 [[maybe_unused]] const uint16_t messageType,
                                                 [[maybe_unused]] const std::vector<uint8_t> &body)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

void Publisher::onReceivedMessage([[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void Publisher::close()
{
    // NETCOM_STUB
}

Socket::Socket &Publisher::getSocket()
{
    // NETCOM_STUB
    return this->socket;
}

std::string Publisher::getEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

uint64_t Publisher::getSequence([[maybe_unused]] const std::string &topic) const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Publisher::getSubscriptionCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::Publisher
