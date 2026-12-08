#include "../include/RolloutServer.h"

namespace netcom::RolloutServer {

RolloutServer::RolloutServer(Context::Context &context,
                             const Clock::Clock &clock,
                             const std::string_view name,
                             const RolloutConfiguration &rolloutConfiguration,
                             const std::vector<uint8_t> &image)
    : GenericWorker::GenericWorker(context, clock, name)
    , ServerHandler::ServerHandler()
    , rolloutConfiguration(rolloutConfiguration)
    , image(image)
    , rolloutPlan(rolloutConfiguration.haltPercent)
    , manifest()
    , routerServer()
    , announcePublisher()
    , routerIndex(0)
    , announceIndex(0)
    , openWaveIndex(0)
    , waveStartTime(std::chrono::milliseconds::zero())
    , nextAnnounceTime(std::chrono::milliseconds::zero())
    , deviceStates()
    , transferSlots()
    , servedChunkCounts()
    , resumedDevices()
    , reportMutex()
    , waveReports()
    , rolloutStatistics()
    , complete(false)
    , halted(false)
    , boundRolloutEndpoint()
{
    // NETCOM_STUB
}

RolloutServer::~RolloutServer()
{
    // stop the thread while the members still exist
    this->stop();
}

std::vector<WaveReport> RolloutServer::getWaveReports() const
{
    // NETCOM_STUB
    return {};
}

RolloutStatistics RolloutServer::getRolloutStatistics() const
{
    // NETCOM_STUB
    return {};
}

bool RolloutServer::getComplete() const
{
    // NETCOM_STUB
    return false;
}

bool RolloutServer::getHalted() const
{
    // NETCOM_STUB
    return false;
}

std::string RolloutServer::getRolloutEndpoint() const
{
    // NETCOM_STUB
    return {};
}

Definitions::MessageStatusType RolloutServer::onReceivedRequest(
    [[maybe_unused]] const netcom::ServerHandler::PeerRequest &peerRequest,
    [[maybe_unused]] std::vector<uint8_t> &response)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

bool RolloutServer::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void RolloutServer::closeSockets()
{
    // NETCOM_STUB
}

void RolloutServer::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                      [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void RolloutServer::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::RolloutServer
