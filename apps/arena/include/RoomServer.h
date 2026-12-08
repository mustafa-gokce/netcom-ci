#ifndef NETCOM_ROOM_SERVER_H
#define NETCOM_ROOM_SERVER_H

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
#include "../../../security/include/TokenAuthority.h"
#include "../../../transport/include/Context.h"
#include "../../../transport/include/GenericWorker.h"
#include "../../../transport/include/Reactor.h"
#include "../../../transport/include/Socket.h"
#include "../include/ArenaDefinitions.h"
#include "../include/RoomSimulation.h"

namespace netcom::RoomServer {

/*
 * Session of a player, keyed by the routing id that its DEALER chose.
 */
struct Session
{
    std::string sessionId; // routing id of the player DEALER, never logged or published
    std::string name;      // name of the player
    uint32_t roomId = 0;   // room of the seat
    uint16_t entityId = 0; // entity of the seat, zero while joining
    ArenaDefinitions::SessionStateType sessionStateType
        = ArenaDefinitions::SessionStateType::UNKNOWN; // state of the session
    std::chrono::milliseconds lostTime
        = std::chrono::milliseconds::zero(); // time at which the session fell silent
    uint64_t joinRequestId = 0;              // request id of the join, the answer carries it
};

/*
 * Counters of the network thread of a room node with the counters of its simulation.
 */
struct RoomServerStatistics
{
    uint64_t sessionCount = 0;        // sessions of every state but LEFT
    uint64_t acceptedJoinCount = 0;   // joins that got a seat
    uint64_t resumedJoinCount = 0;    // lost sessions that came back, by handover or by a new join
    uint64_t refusedJoinCount = 0;    // joins refused for any reason
    uint64_t refusedTicketCount = 0;  // joins with a missing, forged, expired or foreign ticket
    uint64_t reusedTicketCount = 0;   // joins with a ticket that was used before
    uint64_t rateLimitedCount = 0;    // messages dropped by the rate limit of a session
    uint64_t lostSessionCount = 0;    // sessions that fell silent
    uint64_t expiredSessionCount = 0; // lost sessions that did not come back in time
    uint64_t kickCount = 0;           // sessions kicked for cheating, flooding or a ban
    uint64_t bannedJoinCount = 0;     // joins refused by the ban list
    uint64_t unsupportedCount
        = 0; // messages of an unknown type, answered with UNSUPPORTED_MESSAGE_TYPE
    uint64_t malformedCount = 0;  // messages that were not a valid envelope or body
    uint64_t unroutableCount = 0; // messages to a session whose connection is gone
    uint64_t nodeReportCount = 0; // node reports sent to the lobby
    RoomSimulation::SimulationStatistics simulationStatistics; // counters of the simulation thread
};

class RoomServer final : public GenericWorker::GenericWorker
{
public:
    /*
     * Network thread of a room node: the command ROUTER of the player sessions and the DEALER to the lobby (added in L099).
     * A player DEALER sets its routing id to its session id, 16 random bytes, and the ROUTER runs with router_handover.
     * A reconnect with the same session id takes the routing id over, the session resumes in its seat.
     * The session id is the only secret of the session, it is never published, logged or sent to another session.
     * A session falls silent after SESSION_TIMEOUT_MSEC without input or heartbeat, its seat waits SESSION_EXPIRY_MSEC.
     * ZMTP heartbeats close dead connections only, a ROUTER does not tell its owner, the application heartbeats do.
     * With a ticket key a join needs a ticket of the lobby for this node and room, each ticket nonce is used once.
     * Every session has a rate limit, a flood is dropped and counted, a long flood and too many refused inputs kick.
     * A session kicked for cheating bans its name for BAN_PERIOD_MSEC.
     * The node reports its endpoints, load and rooms to the lobby every NODE_REPORT_PERIOD_MSEC with a node token.
     * The simulation runs in its own worker, which this thread starts and stops and reaches over inproc.
     */
    explicit RoomServer(Context::Context &context,
                        const Clock::Clock &clock,
                        std::string_view name,
                        const RoomSimulation::RoomNodeConfiguration &roomNodeConfiguration);
    ~RoomServer() final;

    // delete copy constructor and copy assignment operator
    RoomServer(const RoomServer &) = delete;
    RoomServer &operator=(const RoomServer &) = delete;

    // delete move constructor and move assignment operator
    RoomServer(RoomServer &&) = delete;
    RoomServer &operator=(RoomServer &&) = delete;

public:
    /*
     * Get the bound command endpoint, empty before the start.
     */
    [[nodiscard]] std::string getCommandEndpoint() const;

    /*
     * Get the bound snapshot endpoint of the simulation, empty before the start.
     */
    [[nodiscard]] std::string getSnapshotEndpoint() const;

    /*
     * Get the bound spectator endpoint of the simulation, empty before the start.
     */
    [[nodiscard]] std::string getSpectatorEndpoint() const;

    /*
     * Get the Z85 CURVE public key of the node, empty without a key directory.
     */
    [[nodiscard]] std::string getServerKey() const;

    /*
     * Get the counters of the node, from any thread.
     */
    [[nodiscard]] RoomServerStatistics getRoomServerStatistics() const;

protected:
    /*
     * Load the keys, bind the ROUTER, connect to the lobby, bind the PAIR and start the simulation.
     */
    [[nodiscard]] bool openSockets(Reactor::Reactor &reactor) final;

    /*
     * Kick every session with ROOM_CLOSED, stop the simulation and close the sockets.
     */
    void closeSockets() final;

    /*
     * Handle a message of a player, of the lobby or of the simulation.
     */
    void onReceivedMessage(size_t socketIndex, std::vector<zmq::message_t> &frames) final;

    /*
     * Find silent sessions, expire lost seats and old ticket nonces and bans, and report to the lobby.
     */
    void maintain(std::chrono::milliseconds currentTime) final;

private:
    /*
     * Handle one envelope of a player session.
     */
    void handlePlayerMessage(const std::string &sessionId, const Envelope::Envelope &envelope);

    /*
     * Check a join and hand it to the simulation, or answer it at once with a refusal or a resume.
     */
    void handleJoin(const std::string &sessionId, const Envelope::Envelope &envelope);

    /*
     * Check a ticket for the node and the room, get the status of the check.
     */
    [[nodiscard]] ArenaDefinitions::ArenaStatusType getTicketStatus(
        const std::vector<uint8_t> &ticket, uint32_t roomId, const std::string &name);

    /*
     * Handle one command of the simulation.
     */
    void handleSimulationCommand(std::vector<zmq::message_t> &frames);

    /*
     * Send an envelope to a session, count the session as gone when its connection is.
     */
    void sendToSession(const std::string &sessionId,
                       uint16_t messageType,
                       uint64_t requestId,
                       const std::vector<uint8_t> &body);

    /*
     * Send a KICK to a session, free its seat and ban its name for a cheating reason.
     */
    void kickSession(const std::string &sessionId,
                     ArenaDefinitions::KickReasonType kickReasonType,
                     std::string_view text);

    /*
     * Send the node report with the latest load of the simulation to the lobby.
     */
    void sendNodeReport(std::chrono::milliseconds currentTime);

private:
    const RoomSimulation::RoomNodeConfiguration roomNodeConfiguration; // configuration of the node
    const std::string pairEndpoint;                // inproc endpoint of the simulation PAIR
    Socket::Socket commandSocket;                  // ROUTER of the player sessions
    Socket::Socket lobbySocket;                    // DEALER to the lobby
    Socket::Socket pairSocket;                     // PAIR to the simulation
    RoomSimulation::RoomSimulation roomSimulation; // simulation thread of the node
    std::unique_ptr<TokenAuthority::TokenAuthority>
        tokenAuthority; // checker of the tickets, empty for open rooms
    HeartbeatTracker::HeartbeatTracker heartbeatTracker; // last message of every session
    std::map<std::string, Session> sessions;             // sessions by session id
    std::map<uint64_t, std::string> seatSessions; // session id of every seat by room and entity
    std::map<std::string, std::unique_ptr<RateLimiter::RateLimiter>>
        rateLimiters; // rate limit of every session
    std::map<std::vector<uint8_t>, std::chrono::milliseconds>
        usedTicketNonces; // used nonces until their expiry
    std::map<std::string, std::chrono::milliseconds>
        bannedNames;                           // banned names until the end of the ban
    std::string serverPublicKey;               // Z85 CURVE public key, empty for NULL
    std::string serverSecretKey;               // Z85 CURVE secret key, never logged
    std::vector<uint8_t> lastReportBody;       // latest report of the simulation
    std::chrono::milliseconds nextReportTime;  // time of the next node report
    size_t commandIndex;                       // reactor index of the ROUTER
    size_t lobbyIndex;                         // reactor index of the DEALER
    size_t pairIndex;                          // reactor index of the PAIR
    mutable std::mutex statisticsMutex;        // lock of the endpoints and the statistics
    std::string boundCommandEndpoint;          // bound command endpoint
    RoomServerStatistics roomServerStatistics; // counters of the network thread
};

} // namespace netcom::RoomServer

#endif // NETCOM_ROOM_SERVER_H
