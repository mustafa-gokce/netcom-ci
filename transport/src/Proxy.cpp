#include "../include/Proxy.h"

#include "../../core/include/Endpoint.h"

namespace netcom::Proxy {

std::string_view fromProxyCommandType([[maybe_unused]] const ProxyCommandType proxyCommandType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

ProxyCommandType toProxyCommandType([[maybe_unused]] const std::string_view proxyCommandType)
{
    // NETCOM_STUB
    return ProxyCommandType::UNKNOWN;
}

bool readProxyStatistics([[maybe_unused]] const std::vector<zmq::message_t> &frames,
                         [[maybe_unused]] ProxyStatistics &proxyStatistics)
{
    // NETCOM_STUB
    return false;
}

Proxy::Proxy(Context::Context &context,
             const Clock::Clock &clock,
             const std::string_view name,
             const ProxyConfiguration &proxyConfiguration)
    : GenericWorker::GenericWorker(context, clock, name)
    , proxyConfiguration(proxyConfiguration)
    , controlEndpoint(Endpoint::getInprocEndpoint(std::string(name) + ".control"))
    , frontendSocket(context, proxyConfiguration.frontendSocketType, name)
    , backendSocket(context, proxyConfiguration.backendSocketType, name)
    , captureSocket(context, Definitions::SocketType::PUB, name)
    , controlSocket(context, Definitions::SocketType::REP, name)
    , commandSocket(context, Definitions::SocketType::REQ, name)
    , endpointMutex()
    , frontendEndpoint()
    , backendEndpoint()
    , paused(false)
{
    // NETCOM_STUB
}

Proxy::~Proxy()
{
    // NETCOM_STUB
}

bool Proxy::pause()
{
    // NETCOM_STUB
    return false;
}

bool Proxy::resume()
{
    // NETCOM_STUB
    return false;
}

bool Proxy::getStatistics([[maybe_unused]] ProxyStatistics &proxyStatistics)
{
    // NETCOM_STUB
    return false;
}

void Proxy::stop()
{
    // NETCOM_STUB
}

bool Proxy::getPaused() const
{
    // NETCOM_STUB
    return false;
}

std::string Proxy::getFrontendEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::string Proxy::getBackendEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

bool Proxy::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void Proxy::closeSockets()
{
    // NETCOM_STUB
}

void Proxy::runLoop([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
}

void Proxy::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                              [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void Proxy::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

bool Proxy::sendProxyCommand([[maybe_unused]] const ProxyCommandType proxyCommandType,
                             [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::Proxy
