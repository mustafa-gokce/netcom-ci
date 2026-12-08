#ifndef NETCOM_ROOM_SIMULATION_H
#define NETCOM_ROOM_SIMULATION_H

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
#include "../../../transport/include/Context.h"
#include "../../../transport/include/GenericWorker.h"
#include "../../../transport/include/Reactor.h"
#include "../../../transport/include/Socket.h"
#include "../include/ArenaSettings.h"
#include "../include/Room.h"
#include "../include/TickClock.h"

namespace netcom::RoomSimulation {

/*
 * Configuration of a room node, the options of netcom_arena_room.
 */
struct RoomNodeConfiguration
{
    uint32_t nodeId = 1;           // number of the node, it names the ticket audience and the ports
    std::string commandEndpoint;   // endpoint that the command ROUTER binds
    std::string snapshotEndpoint;  // endpoint that the snapshot PUB binds
    std::string spectatorEndpoint; // endpoint that the spectator XPUB binds
    std::string advertisedAddress; // address in the endpoints that the node reports to the lobby
    std::string lobbyEndpoint; // lobby ROUTER, empty for a node without lobby and with open rooms
    uint64_t seed = 1;         // seed of the first room, the next rooms count up from it
    std::vector<uint8_t> ticketKey; // key of the join tickets and the node token, empty for open rooms
    std::string keyDirectory;       // directory of the arena_room CURVE key pair, empty for NULL
    std::string recordDirectory;    // directory of the replay files, empty for no replay
    size_t roomCapacity = ArenaSettings::MAXIMUM_PLAYERS_PER_ROOM; // players of one room
    size_t maximumRoomCount = ArenaSettings::MAXIMUM_ROOM_COUNT;   // rooms of the node
    std::chrono::milliseconds tickPeriod
        = ArenaSettings::TICK_PERIOD_MSEC; // simulated time of one tick
};

/*
 * Counters of the simulation thread of a room node.
 */
struct SimulationStatistics
{
    uint64_t tickCount = 0;           // ticks of every room run
    uint64_t droppedPeriodCount = 0;  // tick periods dropped after late wake-ups
    uint64_t overBudgetCount = 0;     // steps of the rooms that took longer than the tick budget
    uint64_t tickTimeP50 = 0;         // median step time of the rooms of the node in microseconds
    uint64_t tickTimeP99 = 0;         // 99th percentile of the step time in microseconds
    uint64_t roomCount = 0;           // open rooms
    uint64_t playerCount = 0;         // seated players
    uint64_t refusedInputCount = 0;   // inputs refused by the input queues
    uint64_t kickCount = 0;           // sessions kicked for refused inputs
    uint64_t keyframeCount = 0;       // keyframes sent on every channel
    uint64_t deltaCount = 0;          // deltas sent on every channel
    uint64_t nackCount = 0;           // NACKs answered
    uint64_t snapshotByteCount = 0;   // body bytes of every snapshot
    uint64_t spectatorFrameCount = 0; // spectator keyframes published
    uint64_t watchedRoomCount = 0;    // rooms with a spectator subscription
};

class RoomSimulation final : public GenericWorker::GenericWorker
{
public:
    /*
     * Simulation thread of a room node: the rooms, the tick clock, the snapshot PUB and the spectator XPUB (added in L099).
     * It talks to the network thread over one inproc PAIR only, the network thread owns every session socket.
     * The loop waits in the reactor until the next tick is due, the reactor alone would wake only every poll period.
     * The ticks run from maintain(), a late wake-up runs the bounded catch-up of the tick clock.
     * The XPUB runs with xpub_verbose, so every subscription to a spectator topic reaches the simulation.
     * A spectator topic is published only while somebody subscribes to it.
     * NOTE: the step time is measured with the steady clock for the statistics, the ticks follow the injected clock.
     */
    explicit RoomSimulation(Context::Context &context,
                            const Clock::Clock &clock,
                            std::string_view name,
                            const RoomNodeConfiguration &roomNodeConfiguration,
                            const std::string &pairEndpoint);
    ~RoomSimulation() final;

    // delete copy constructor and copy assignment operator
    RoomSimulation(const RoomSimulation &) = delete;
    RoomSimulation &operator=(const RoomSimulation &) = delete;

    // delete move constructor and move assignment operator
    RoomSimulation(RoomSimulation &&) = delete;
    RoomSimulation &operator=(RoomSimulation &&) = delete;

public:
    /*
     * Get the bound snapshot endpoint, empty before the start.
     */
    [[nodiscard]] std::string getSnapshotEndpoint() const;

    /*
     * Get the bound spectator endpoint, empty before the start.
     */
    [[nodiscard]] std::string getSpectatorEndpoint() const;

    /*
     * Get the counters of the simulation, from any thread.
     */
    [[nodiscard]] SimulationStatistics getSimulationStatistics() const;

protected:
    /*
     * Connect the PAIR to the network thread, bind the PUB and the XPUB and start the tick clock.
     */
    [[nodiscard]] bool openSockets(Reactor::Reactor &reactor) final;

    /*
     * Close the rooms with their replays and the sockets.
     */
    void closeSockets() final;

    /*
     * Wait in the reactor until the next tick is due, until the thread pipe stops the reactor.
     */
    void runLoop(Reactor::Reactor &reactor) final;

    /*
     * Handle a command of the network thread or a subscription of the spectator XPUB.
     */
    void onReceivedMessage(size_t socketIndex, std::vector<zmq::message_t> &frames) final;

    /*
     * Run the due ticks of every room and send their packets.
     */
    void maintain(std::chrono::milliseconds currentTime) final;

private:
    /*
     * Handle one command of the network thread.
     */
    void handleCommand(std::vector<zmq::message_t> &frames);

    /*
     * Handle one subscription or unsubscription of a spectator topic.
     */
    void handleSubscription(const zmq::message_t &frame);

    /*
     * Run one tick of every room and send the packets.
     */
    void stepRooms(std::chrono::milliseconds wallTime);

    /*
     * Send a packet of a room to its channel.
     */
    void sendPacket(uint32_t roomId, const Room::RoomPacket &roomPacket);

    /*
     * Hand the load and the rooms of the node to the network thread for the node report.
     */
    void sendReport();

private:
    const RoomNodeConfiguration roomNodeConfiguration;     // configuration of the node
    const std::string pairEndpoint;                        // inproc endpoint of the network thread
    Socket::Socket pairSocket;                             // PAIR to the network thread
    Socket::Socket snapshotSocket;                         // PUB of the room topics
    Socket::Socket spectatorSocket;                        // XPUB of the spectator topics
    TickClock::TickClock tickClock;                        // fixed-timestep clock of the rooms
    std::map<uint32_t, std::unique_ptr<Room::Room>> rooms; // open rooms by id
    std::map<uint32_t, size_t> spectatorCounts;            // subscriptions of each spectator topic
    std::vector<uint64_t> stepTimes;                       // latest step times in microseconds
    size_t pairIndex;                                      // reactor index of the PAIR
    size_t spectatorIndex;                                 // reactor index of the XPUB
    std::chrono::milliseconds nextReportTime;  // time of the next report to the network thread
    mutable std::mutex statisticsMutex;        // lock of the endpoints and the statistics
    std::string boundSnapshotEndpoint;         // bound snapshot endpoint
    std::string boundSpectatorEndpoint;        // bound spectator endpoint
    SimulationStatistics simulationStatistics; // counters of the simulation
};

} // namespace netcom::RoomSimulation

#endif // NETCOM_ROOM_SIMULATION_H
