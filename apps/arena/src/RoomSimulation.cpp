#include "../include/RoomSimulation.h"

namespace netcom::RoomSimulation {

RoomSimulation::RoomSimulation(Context::Context &context,
                               const Clock::Clock &clock,
                               const std::string_view name,
                               const RoomNodeConfiguration &roomNodeConfiguration,
                               const std::string &pairEndpoint)
    : GenericWorker::GenericWorker(context, clock, name)
    , roomNodeConfiguration(roomNodeConfiguration)
    , pairEndpoint(pairEndpoint)
    , pairSocket(context, Definitions::SocketType::PAIR, name)
    , snapshotSocket(context, Definitions::SocketType::PUB, name)
    , spectatorSocket(context, Definitions::SocketType::XPUB, name)
    , tickClock(roomNodeConfiguration.tickPeriod, ArenaSettings::MAXIMUM_CATCH_UP_TICKS)
    , rooms()
    , spectatorCounts()
    , stepTimes()
    , pairIndex(0)
    , spectatorIndex(0)
    , nextReportTime(std::chrono::milliseconds::zero())
    , statisticsMutex()
    , boundSnapshotEndpoint()
    , boundSpectatorEndpoint()
    , simulationStatistics()
{
    // NETCOM_STUB
}

RoomSimulation::~RoomSimulation()
{
    // NETCOM_STUB
}

std::string RoomSimulation::getSnapshotEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::string RoomSimulation::getSpectatorEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

SimulationStatistics RoomSimulation::getSimulationStatistics() const
{
    // NETCOM_STUB
    return SimulationStatistics();
}

bool RoomSimulation::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void RoomSimulation::closeSockets()
{
    // NETCOM_STUB
}

void RoomSimulation::runLoop([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
}

void RoomSimulation::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                       [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void RoomSimulation::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void RoomSimulation::handleCommand([[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void RoomSimulation::handleSubscription([[maybe_unused]] const zmq::message_t &frame)
{
    // NETCOM_STUB
}

void RoomSimulation::stepRooms([[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
}

void RoomSimulation::sendPacket([[maybe_unused]] const uint32_t roomId,
                                [[maybe_unused]] const Room::RoomPacket &roomPacket)
{
    // NETCOM_STUB
}

void RoomSimulation::sendReport()
{
    // NETCOM_STUB
}

} // namespace netcom::RoomSimulation
