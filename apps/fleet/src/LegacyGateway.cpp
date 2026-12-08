#include "../include/LegacyGateway.h"

namespace netcom::LegacyGateway {

LegacyGateway::LegacyGateway(Context::Context &context,
                             const Clock::Clock &clock,
                             const std::string_view name,
                             const std::string &legacyEndpoint,
                             const std::string &liveEndpoint,
                             const std::string &durableEndpoint,
                             const SocketOptions::SocketOptions &upstreamSocketOptions)
    : GenericWorker::GenericWorker(context, clock, name)
    , legacyEndpoint(legacyEndpoint)
    , liveEndpoint(liveEndpoint)
    , durableEndpoint(durableEndpoint)
    , upstreamSocketOptions(upstreamSocketOptions)
    , streamSocket(context, Definitions::SocketType::STREAM, std::string(name) + ".stream")
    , livePublisher()
    , durableSocket(context, Definitions::SocketType::PUSH, std::string(name) + ".durable")
    , streamIndex(0)
    , legacyConnections()
    , statisticsMutex()
    , gatewayStatistics()
    , boundLegacyEndpoint()
{
    // NETCOM_STUB
}

LegacyGateway::~LegacyGateway()
{
    // stop the thread while the members still exist
    this->stop();
}

GatewayStatistics LegacyGateway::getGatewayStatistics() const
{
    // NETCOM_STUB
    return {};
}

std::string LegacyGateway::getLegacyEndpoint() const
{
    // NETCOM_STUB
    return {};
}

bool LegacyGateway::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void LegacyGateway::closeSockets()
{
    // NETCOM_STUB
}

void LegacyGateway::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                      [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void LegacyGateway::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

bool LegacyGateway::handleBytes([[maybe_unused]] LegacyConnection &legacyConnection,
                                [[maybe_unused]] const uint8_t *data,
                                [[maybe_unused]] const size_t size,
                                [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return false;
}

void LegacyGateway::closeConnection([[maybe_unused]] const std::string &routingId)
{
    // NETCOM_STUB
}

} // namespace netcom::LegacyGateway
