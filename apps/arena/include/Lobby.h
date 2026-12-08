#ifndef NETCOM_LOBBY_H
#define NETCOM_LOBBY_H

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#include <zmq.hpp>

#include "../../../core/include/Clock.h"
#include "../../../core/include/RateLimiter.h"
#include "../../../message/include/Envelope.h"
#include "../../../patterns/include/HeartbeatTracker.h"
#include "../../../patterns/include/WorkerSelector.h"
#include "../../../security/include/TokenAuthority.h"
#include "../../../transport/include/Context.h"
#include "../../../transport/include/GenericWorker.h"
#include "../../../transport/include/Reactor.h"
#include "../../../transport/include/Socket.h"
#include "../include/ArenaMessages.h"
#include "../include/ArenaSettings.h"
#include "../include/SpectatorProxy.h"

namespace netcom::Lobby {

/*
 * Configuration of a lobby, the options of netcom_arena_lobby.
 */
struct LobbyConfiguration
{
    std::string endpoint;          // endpoint that the ROUTER of the players and the nodes binds
    std::string spectatorEndpoint; // endpoint that the spectator proxy binds, empty for no proxy
    std::vector<uint8_t> ticketKey; // key of the join tickets and the node tokens, empty for open rooms
    std::string keyDirectory;       // directory of the arena_lobby CURVE key pair, empty for NULL
    size_t roomPlayerCount
        = ArenaSettings::ROOM_PLAYER_COUNT; // players that the lobby places into one room
    uint32_t seed = 1;                      // seed of the placement and the room ids
};

/*
 * Room node as the lobby knows it from its reports.
 */
struct NodeEntry
{
    std::string peerId;                   // routing id of the node DEALER
    ArenaMessages::NodeStatus nodeStatus; // latest report of the node
    size_t workerIndex = 0;               // worker of the node in the selector
};

/*
 * Room as the lobby placed it.
 */
struct RoomEntry
{
    uint32_t roomId = 0;                  // id of the room, unique for the lobby
    uint32_t nodeId = 0;                  // node of the room
    std::vector<std::string> playerNames; // seated players of the latest report
    size_t pendingCount = 0;              // tickets issued that the node has not reported yet
    bool reported = false;                // node reported the room at least once
};

/*
 * Seat that waits for a player of a dead node.
 */
struct Reservation
{
    std::string name;            // name of the player
    uint32_t roomId = 0;         // new room of the player
    uint32_t previousRoomId = 0; // room of the dead node
    std::chrono::milliseconds expiryTime
        = std::chrono::milliseconds::zero(); // time at which the seat is given up
};

/*
 * Counters of a lobby with the counters of its spectator proxy.
 */
struct LobbyStatistics
{
    uint64_t nodeCount = 0;           // living room nodes
    uint64_t roomCount = 0;           // placed rooms
    uint64_t playerCount = 0;         // players of the latest node reports
    uint64_t matchCount = 0;          // match requests answered with a room
    uint64_t refusedMatchCount = 0;   // match requests refused for any reason
    uint64_t noNodeCount = 0;         // match requests without a node with space
    uint64_t ticketCount = 0;         // join tickets issued
    uint64_t deadNodeCount = 0;       // nodes that fell silent
    uint64_t replacedPlayerCount = 0; // players re-placed from dead nodes
    uint64_t reservationCount = 0;    // reservations that wait
    uint64_t refusedReportCount = 0;  // node reports with a missing or wrong node token
    uint64_t rateLimitedCount = 0;    // messages dropped by the rate limit of a peer
    uint64_t unsupportedCount = 0;    // messages of an unknown type
    uint64_t malformedCount = 0;      // messages that were not a valid envelope or body
    SpectatorProxy::SpectatorStatistics spectatorStatistics; // counters of the spectator proxy
};

class Lobby final : public GenericWorker::GenericWorker
{
public:
    /*
     * Lobby of the arena: matchmaking, placement of rooms by load, join tickets and failover of dead nodes (added in L104).
     * Players and room nodes share one ROUTER, a node report tells a node from a player.
     * The nodes are tracked by a HeartbeatTracker fed by their reports, which carry their load and their rooms.
     * A new room goes to the least loaded node through a WorkerSelector, one worker per node, one credit per free room.
     * A match fills the open rooms first, counting the tickets that the nodes have not reported yet.
     * With a ticket key every answer carries a ticket for the name, the node and the room, valid TICKET_LIFETIME_MSEC.
     * A node report must carry a node token of the same key, so nobody can register a node of their own.
     * A dead node gives its players reservations in new rooms on the living nodes, their match state is lost.
     * The lobby logs "re-placed N players of room R on node M (match state lost)" for every room of a dead node.
     * The lobby starts and stops the spectator proxy and tells it the spectator endpoints of the living nodes.
     */
    explicit Lobby(Context::Context &context,
                   const Clock::Clock &clock,
                   std::string_view name,
                   const LobbyConfiguration &lobbyConfiguration);
    ~Lobby() final;

    // delete copy constructor and copy assignment operator
    Lobby(const Lobby &) = delete;
    Lobby &operator=(const Lobby &) = delete;

    // delete move constructor and move assignment operator
    Lobby(Lobby &&) = delete;
    Lobby &operator=(Lobby &&) = delete;

public:
    /*
     * Get the bound endpoint of the ROUTER, empty before the start.
     */
    [[nodiscard]] std::string getEndpoint() const;

    /*
     * Get the bound spectator endpoint of the proxy, empty before the start or without a proxy.
     */
    [[nodiscard]] std::string getSpectatorEndpoint() const;

    /*
     * Get the Z85 CURVE public key of the lobby, empty without a key directory.
     */
    [[nodiscard]] std::string getServerKey() const;

    /*
     * Get the counters of the lobby, from any thread.
     */
    [[nodiscard]] LobbyStatistics getLobbyStatistics() const;

protected:
    /*
     * Load the keys, bind the ROUTER and the command PAIR and start the spectator proxy.
     */
    [[nodiscard]] bool openSockets(Reactor::Reactor &reactor) final;

    /*
     * Stop the spectator proxy and close the sockets.
     */
    void closeSockets() final;

    /*
     * Handle a match request of a player or a report of a node.
     */
    void onReceivedMessage(size_t socketIndex, std::vector<zmq::message_t> &frames) final;

    /*
     * Find dead nodes and re-place their players, drop expired reservations and pending seats.
     */
    void maintain(std::chrono::milliseconds currentTime) final;

private:
    /*
     * Answer a match request with a seat or a refusal.
     */
    void handleMatchRequest(const std::string &peerId, const Envelope::Envelope &envelope);

    /*
     * Check and apply a node report.
     */
    void handleNodeReport(const std::string &peerId, const Envelope::Envelope &envelope);

    /*
     * Get a room with a free seat, placing a new one on the least loaded node, false when no node has space.
     */
    [[nodiscard]] bool getRoomWithSeat(uint32_t &roomId);

    /*
     * Fill the answer of a seat in a room, with a ticket for the name when the lobby has a ticket key.
     */
    [[nodiscard]] bool getMatchResult(uint32_t roomId,
                                      const std::string &playerName,
                                      bool replaced,
                                      ArenaMessages::MatchResult &matchResult);

    /*
     * Remove a dead node and re-place the players of each of its rooms.
     */
    void replaceNode(uint32_t nodeId, std::chrono::milliseconds currentTime);

    /*
     * Send an envelope to a peer of the ROUTER.
     */
    void sendToPeer(const std::string &peerId,
                    uint16_t messageType,
                    uint64_t requestId,
                    const std::vector<uint8_t> &body);

private:
    const LobbyConfiguration lobbyConfiguration; // configuration of the lobby
    const std::string commandEndpoint;           // inproc endpoint of the spectator command PAIR
    Socket::Socket routerSocket;                 // ROUTER of the players and the nodes
    Socket::Socket commandSocket;                // PAIR to the spectator proxy
    std::unique_ptr<SpectatorProxy::SpectatorProxy>
        spectatorProxy; // proxy of the spectators, empty for none
    std::unique_ptr<TokenAuthority::TokenAuthority>
        tokenAuthority;                                  // issuer of tickets, empty for open rooms
    HeartbeatTracker::HeartbeatTracker heartbeatTracker; // last report of every node by node id text
    WorkerSelector::WorkerSelector workerSelector;   // least loaded placement, one worker per node
    std::map<uint32_t, NodeEntry> nodeEntries;       // living nodes by node id
    std::map<uint32_t, RoomEntry> roomEntries;       // placed rooms by room id
    std::map<std::string, Reservation> reservations; // seats of re-placed players by name
    std::map<std::string, std::unique_ptr<RateLimiter::RateLimiter>>
        rateLimiters;                   // rate limit of every peer
    std::string serverPublicKey;        // Z85 CURVE public key, empty for NULL
    std::string serverSecretKey;        // Z85 CURVE secret key, never logged
    uint32_t nextRoomId;                // id of the next placed room
    size_t routerIndex;                 // reactor index of the ROUTER
    mutable std::mutex statisticsMutex; // lock of the endpoint and the statistics
    std::string boundEndpoint;          // bound ROUTER endpoint
    LobbyStatistics lobbyStatistics;    // counters of the lobby
};

} // namespace netcom::Lobby

#endif // NETCOM_LOBBY_H
