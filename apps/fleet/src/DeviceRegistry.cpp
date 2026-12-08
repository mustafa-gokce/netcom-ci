#include "../include/DeviceRegistry.h"

namespace netcom::DeviceRegistry {

DeviceRegistry::DeviceRegistry(Context::Context &context,
                               const Clock::Clock &clock,
                               const std::string_view name,
                               const DeviceRegistryConfiguration &deviceRegistryConfiguration)
    : GenericWorker::GenericWorker(context, clock, name)
    , ServerHandler::ServerHandler()
    , deviceRegistryConfiguration(deviceRegistryConfiguration)
    , snapshotServer()
    , updatePublisher()
    , presenceSocket(context, Definitions::SocketType::PULL, std::string(name) + ".presence")
    , snapshotIndex(0)
    , updateIndex(0)
    , presenceIndex(0)
    , entries()
    , expiryTimes()
    , nextHeartbeatTime(std::chrono::milliseconds::zero())
    , statisticsMutex()
    , registryStatistics()
    , boundSnapshotEndpoint()
    , boundUpdateEndpoint()
    , boundPresenceEndpoint()
{
    // NETCOM_STUB
}

DeviceRegistry::~DeviceRegistry()
{
    // stop the thread while the members still exist
    this->stop();
}

RegistryStatistics DeviceRegistry::getRegistryStatistics() const
{
    // NETCOM_STUB
    return {};
}

std::string DeviceRegistry::getSnapshotEndpoint() const
{
    // NETCOM_STUB
    return {};
}

std::string DeviceRegistry::getUpdateEndpoint() const
{
    // NETCOM_STUB
    return {};
}

std::string DeviceRegistry::getPresenceEndpoint() const
{
    // NETCOM_STUB
    return {};
}

Definitions::MessageStatusType DeviceRegistry::onReceivedRequest(
    [[maybe_unused]] const netcom::ServerHandler::PeerRequest &peerRequest,
    [[maybe_unused]] std::vector<uint8_t> &response)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

bool DeviceRegistry::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void DeviceRegistry::closeSockets()
{
    // NETCOM_STUB
}

void DeviceRegistry::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                       [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void DeviceRegistry::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void DeviceRegistry::applyPresenceUpdate(
    [[maybe_unused]] const FleetMessages::PresenceUpdate &presenceUpdate,
    [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void DeviceRegistry::publishEntry([[maybe_unused]] FleetMessages::RegistryEntry &registryEntry)
{
    // NETCOM_STUB
}

} // namespace netcom::DeviceRegistry
