#include "../include/DeviceFleet.h"

namespace netcom::DeviceFleet {

DeviceFleet::DeviceFleet(Context::Context &context,
                         const Clock::Clock &clock,
                         const std::string_view name,
                         const DeviceFleetConfiguration &deviceFleetConfiguration)
    : GenericWorker::GenericWorker(context, clock, name)
    , ServerHandler::ServerHandler()
    , RequestHandler::RequestHandler()
    , deviceFleetConfiguration(deviceFleetConfiguration)
    , generator(deviceFleetConfiguration.seed)
    , simulatedDevices()
    , deviceIndexes()
    , shardMap(deviceFleetConfiguration.seed, FleetSettings::SHARD_VIRTUAL_NODE_COUNT)
    , livePublishers()
    , durableSockets()
    , pendingBatches()
    , presenceSocket()
    , commandServer()
    , rolloutClient()
    , announceSocket()
    , firmwareDownloaders()
    , rolloutRequests()
    , retryPolicy(deviceFleetConfiguration.seed)
    , commandIndex(0)
    , rolloutIndex(0)
    , announceIndex(0)
    , stateMutex()
    , requestedDropouts()
    , sampleRates()
    , firmwareVersions()
    , rolloutStateTypes()
    , lastRetryReportText()
    , boundCommandEndpoint()
    , boundLiveEndpoint()
    , sampleCount(0)
    , batchCount(0)
    , givenUpBatchCount(0)
    , commandCount(0)
    , dropoutCount(0)
{
    // NETCOM_STUB
}

DeviceFleet::~DeviceFleet()
{
    // stop the thread while the members still exist
    this->stop();
}

void DeviceFleet::requestDropout([[maybe_unused]] const std::string &deviceName,
                                 [[maybe_unused]] const std::chrono::milliseconds duration)
{
    // NETCOM_STUB
}

std::vector<std::string> DeviceFleet::getDeviceNames() const
{
    // NETCOM_STUB
    return {};
}

uint32_t DeviceFleet::getSampleRate([[maybe_unused]] const std::string &deviceName) const
{
    // NETCOM_STUB
    return 0;
}

std::string DeviceFleet::getFirmwareVersion([[maybe_unused]] const std::string &deviceName) const
{
    // NETCOM_STUB
    return {};
}

FleetDefinitions::RolloutStateType DeviceFleet::getRolloutStateType(
    [[maybe_unused]] const std::string &deviceName) const
{
    // NETCOM_STUB
    return FleetDefinitions::RolloutStateType::UNKNOWN;
}

uint64_t DeviceFleet::getSampleCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t DeviceFleet::getBatchCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t DeviceFleet::getGivenUpBatchCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t DeviceFleet::getCommandCount() const
{
    // NETCOM_STUB
    return 0;
}

size_t DeviceFleet::getDropoutCount() const
{
    // NETCOM_STUB
    return 0;
}

std::string DeviceFleet::getLastRetryReportText() const
{
    // NETCOM_STUB
    return {};
}

std::string DeviceFleet::getCommandEndpoint() const
{
    // NETCOM_STUB
    return {};
}

std::string DeviceFleet::getLiveEndpoint() const
{
    // NETCOM_STUB
    return {};
}

Definitions::MessageStatusType DeviceFleet::onReceivedRequest(
    [[maybe_unused]] const netcom::ServerHandler::PeerRequest &peerRequest,
    [[maybe_unused]] std::vector<uint8_t> &response)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

void DeviceFleet::onReceivedResponse([[maybe_unused]] const uint64_t requestId,
                                     [[maybe_unused]] const uint16_t messageType,
                                     [[maybe_unused]] const std::vector<uint8_t> &body)
{
    // NETCOM_STUB
}

void DeviceFleet::onReceivedRetryReport([[maybe_unused]] const RetryReport::RetryReport &retryReport)
{
    // NETCOM_STUB
}

bool DeviceFleet::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void DeviceFleet::closeSockets()
{
    // NETCOM_STUB
}

void DeviceFleet::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                    [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void DeviceFleet::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void DeviceFleet::createDevices()
{
    // NETCOM_STUB
}

void DeviceFleet::sampleDevice([[maybe_unused]] SimulatedDevice &simulatedDevice,
                               [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void DeviceFleet::queueBatch([[maybe_unused]] SimulatedDevice &simulatedDevice,
                             [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void DeviceFleet::sendPendingBatches([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void DeviceFleet::sendPresence(
    [[maybe_unused]] const SimulatedDevice &simulatedDevice,
    [[maybe_unused]] const FleetDefinitions::PresenceStateType presenceStateType)
{
    // NETCOM_STUB
}

void DeviceFleet::updateBurstsAndDropouts(
    [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void DeviceFleet::driveDownloads([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::DeviceFleet
