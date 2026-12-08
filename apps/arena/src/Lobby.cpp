#include "../include/Lobby.h"

#include "../../../core/include/Endpoint.h"

namespace netcom::Lobby {

Lobby::Lobby(Context::Context &context,
             const Clock::Clock &clock,
             const std::string_view name,
             const LobbyConfiguration &lobbyConfiguration)
    : GenericWorker::GenericWorker(context, clock, name)
    , lobbyConfiguration(lobbyConfiguration)
    , commandEndpoint(Endpoint::getInprocEndpoint(std::string(name) + ".spectators"))
    , routerSocket(context, Definitions::SocketType::ROUTER, name)
    , commandSocket(context, Definitions::SocketType::PAIR, name)
    , spectatorProxy(nullptr)
    , tokenAuthority(nullptr)
    , heartbeatTracker(ArenaSettings::NODE_TIMEOUT_MSEC)
    , workerSelector(WorkerSelector::SelectionStrategyType::LEAST_LOADED, lobbyConfiguration.seed)
    , nodeEntries()
    , roomEntries()
    , reservations()
    , rateLimiters()
    , serverPublicKey()
    , serverSecretKey()
    , nextRoomId(1)
    , routerIndex(0)
    , statisticsMutex()
    , boundEndpoint()
    , lobbyStatistics()
{
    // NETCOM_STUB
}

Lobby::~Lobby()
{
    // NETCOM_STUB
}

std::string Lobby::getEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::string Lobby::getSpectatorEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::string Lobby::getServerKey() const
{
    // NETCOM_STUB
    return std::string();
}

LobbyStatistics Lobby::getLobbyStatistics() const
{
    // NETCOM_STUB
    return LobbyStatistics();
}

bool Lobby::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void Lobby::closeSockets()
{
    // NETCOM_STUB
}

void Lobby::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                              [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void Lobby::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void Lobby::handleMatchRequest([[maybe_unused]] const std::string &peerId,
                               [[maybe_unused]] const Envelope::Envelope &envelope)
{
    // NETCOM_STUB
}

void Lobby::handleNodeReport([[maybe_unused]] const std::string &peerId,
                             [[maybe_unused]] const Envelope::Envelope &envelope)
{
    // NETCOM_STUB
}

bool Lobby::getRoomWithSeat([[maybe_unused]] uint32_t &roomId)
{
    // NETCOM_STUB
    return false;
}

bool Lobby::getMatchResult([[maybe_unused]] const uint32_t roomId,
                           [[maybe_unused]] const std::string &playerName,
                           [[maybe_unused]] const bool replaced,
                           [[maybe_unused]] ArenaMessages::MatchResult &matchResult)
{
    // NETCOM_STUB
    return false;
}

void Lobby::replaceNode([[maybe_unused]] const uint32_t nodeId,
                        [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void Lobby::sendToPeer([[maybe_unused]] const std::string &peerId,
                       [[maybe_unused]] const uint16_t messageType,
                       [[maybe_unused]] const uint64_t requestId,
                       [[maybe_unused]] const std::vector<uint8_t> &body)
{
    // NETCOM_STUB
}

} // namespace netcom::Lobby
