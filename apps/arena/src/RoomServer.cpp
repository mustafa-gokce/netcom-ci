#include "../include/RoomServer.h"

#include "../../../core/include/Endpoint.h"

namespace netcom::RoomServer {

RoomServer::RoomServer(Context::Context &context,
                       const Clock::Clock &clock,
                       const std::string_view name,
                       const RoomSimulation::RoomNodeConfiguration &roomNodeConfiguration)
    : GenericWorker::GenericWorker(context, clock, name)
    , roomNodeConfiguration(roomNodeConfiguration)
    , pairEndpoint(Endpoint::getInprocEndpoint(std::string(name) + ".simulation"))
    , commandSocket(context, Definitions::SocketType::ROUTER, name)
    , lobbySocket(context, Definitions::SocketType::DEALER, name)
    , pairSocket(context, Definitions::SocketType::PAIR, name)
    , roomSimulation(context,
                     clock,
                     std::string(name) + ".simulation",
                     roomNodeConfiguration,
                     this->pairEndpoint)
    , tokenAuthority(nullptr)
    , heartbeatTracker(ArenaSettings::SESSION_TIMEOUT_MSEC)
    , sessions()
    , seatSessions()
    , rateLimiters()
    , usedTicketNonces()
    , bannedNames()
    , serverPublicKey()
    , serverSecretKey()
    , lastReportBody()
    , nextReportTime(std::chrono::milliseconds::zero())
    , commandIndex(0)
    , lobbyIndex(0)
    , pairIndex(0)
    , statisticsMutex()
    , boundCommandEndpoint()
    , roomServerStatistics()
{
    // NETCOM_STUB
}

RoomServer::~RoomServer()
{
    // NETCOM_STUB
}

std::string RoomServer::getCommandEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::string RoomServer::getSnapshotEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::string RoomServer::getSpectatorEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::string RoomServer::getServerKey() const
{
    // NETCOM_STUB
    return std::string();
}

RoomServerStatistics RoomServer::getRoomServerStatistics() const
{
    // NETCOM_STUB
    return RoomServerStatistics();
}

bool RoomServer::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void RoomServer::closeSockets()
{
    // NETCOM_STUB
}

void RoomServer::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                   [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void RoomServer::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void RoomServer::handlePlayerMessage([[maybe_unused]] const std::string &sessionId,
                                     [[maybe_unused]] const Envelope::Envelope &envelope)
{
    // NETCOM_STUB
}

void RoomServer::handleJoin([[maybe_unused]] const std::string &sessionId,
                            [[maybe_unused]] const Envelope::Envelope &envelope)
{
    // NETCOM_STUB
}

ArenaDefinitions::ArenaStatusType RoomServer::getTicketStatus(
    [[maybe_unused]] const std::vector<uint8_t> &ticket,
    [[maybe_unused]] const uint32_t roomId,
    [[maybe_unused]] const std::string &name)
{
    // NETCOM_STUB
    return ArenaDefinitions::ArenaStatusType::UNKNOWN;
}

void RoomServer::handleSimulationCommand([[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void RoomServer::sendToSession([[maybe_unused]] const std::string &sessionId,
                               [[maybe_unused]] const uint16_t messageType,
                               [[maybe_unused]] const uint64_t requestId,
                               [[maybe_unused]] const std::vector<uint8_t> &body)
{
    // NETCOM_STUB
}

void RoomServer::kickSession([[maybe_unused]] const std::string &sessionId,
                             [[maybe_unused]] const ArenaDefinitions::KickReasonType kickReasonType,
                             [[maybe_unused]] const std::string_view text)
{
    // NETCOM_STUB
}

void RoomServer::sendNodeReport([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::RoomServer
