#include "../include/SpectatorProxy.h"

namespace netcom::SpectatorProxy {

SpectatorProxy::SpectatorProxy(Context::Context &context,
                               const Clock::Clock &clock,
                               const std::string_view name,
                               const std::string &spectatorEndpoint,
                               const std::string &commandEndpoint)
    : GenericWorker::GenericWorker(context, clock, name)
    , spectatorEndpoint(spectatorEndpoint)
    , commandEndpoint(commandEndpoint)
    , upstreamSocket(context, Definitions::SocketType::XSUB, name)
    , downstreamSocket(context, Definitions::SocketType::XPUB, name)
    , commandSocket(context, Definitions::SocketType::PAIR, name)
    , nodeEndpoints()
    , upstreamIndex(0)
    , downstreamIndex(0)
    , commandIndex(0)
    , statisticsMutex()
    , boundSpectatorEndpoint()
    , spectatorStatistics()
{
    // NETCOM_STUB
}

SpectatorProxy::~SpectatorProxy()
{
    // NETCOM_STUB
}

std::string SpectatorProxy::getSpectatorEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

SpectatorStatistics SpectatorProxy::getSpectatorStatistics() const
{
    // NETCOM_STUB
    return SpectatorStatistics();
}

bool SpectatorProxy::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void SpectatorProxy::closeSockets()
{
    // NETCOM_STUB
}

void SpectatorProxy::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                       [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void SpectatorProxy::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void SpectatorProxy::handleCommand([[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

} // namespace netcom::SpectatorProxy
