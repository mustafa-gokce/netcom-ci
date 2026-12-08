#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/arena/include/ArenaDefinitions.h"
#include "../apps/arena/include/ArenaMessages.h"
#include "../apps/arena/include/ArenaSettings.h"
#include "../apps/arena/include/Room.h"
#include "../apps/arena/include/RoomServer.h"
#include "../apps/arena/include/SnapshotBuilder.h"
#include "../apps/arena/include/World.h"
#include "../core/include/Definitions.h"
#include "../core/include/Settings.h"
#include "../message/include/ControlMessages.h"
#include "../message/include/Envelope.h"
#include "../security/include/Crypto.h"
#include "../security/include/CurveKeyPair.h"
#include "../security/include/CurveKeys.h"
#include "../security/include/KeyStore.h"
#include "../security/include/TokenAuthority.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"
#include "../transport/include/Socket.h"

using namespace netcom;
using namespace std::chrono_literals;

namespace {

class MockPlayer final
{
public:
    /*
     * Player of the tests: a DEALER whose routing id is its session id, with the messages it received.
     */
    explicit MockPlayer(Context::Context &context, const uint8_t number)
        : sessionId(ArenaSettings::SESSION_ID_SIZE, number)
        , socket(context, Definitions::SocketType::DEALER, "mock player " + std::to_string(number))
        , received()
        , nextRequestId(1)
        , snapshotTick(0)
        , acknowledgedSequence(0)
        , keyframeCount(0)
        , deltaCount(0)
        , keyframeStates()
    {}
    ~MockPlayer() = default;

    // delete copy constructor and copy assignment operator
    MockPlayer(const MockPlayer &) = delete;
    MockPlayer &operator=(const MockPlayer &) = delete;

    // delete move constructor and move assignment operator
    MockPlayer(MockPlayer &&) = delete;
    MockPlayer &operator=(MockPlayer &&) = delete;

public:
    /*
     * Open the DEALER with the session id as routing id and connect it, CURVE when a server key is given.
     */
    [[nodiscard]] bool open(const std::string &endpoint,
                            const std::string &serverKey = std::string())
    {
        // the routing id is the session id
        SocketOptions::SocketOptions socketOptions;
        socketOptions.routingId = this->sessionId;
        if (!serverKey.empty()) {
            CurveKeyPair::CurveKeyPair curveKeyPair;
            if (CurveKeys::generate(curveKeyPair) != CurveKeys::KeyStatusType::VALID) {
                return false;
            }
            socketOptions.mechanismType = Definitions::MechanismType::CURVE;
            socketOptions.curvePublicKey = curveKeyPair.publicKey;
            socketOptions.curveSecretKey = curveKeyPair.secretKey;
            socketOptions.curveServerKey = serverKey;
        }

        // expose whether the player connected
        return this->socket.open(socketOptions) == Definitions::SocketStatusType::OPENED
               && this->socket.connect(endpoint) == Definitions::SocketStatusType::CONNECTED;
    }

    /*
     * Send an envelope of a message type with the next request id and get the request id.
     */
    uint64_t send(const uint16_t messageType, const std::vector<uint8_t> &body)
    {
        // build the envelope
        const uint64_t requestId = this->nextRequestId;
        ++this->nextRequestId;
        const Envelope::Envelope envelope(messageType, requestId, 1700000000000ms, body);
        REQUIRE(envelope.getValid());
        this->sendBytes(envelope.getBytes());
        return requestId;
    }

    /*
     * Send bytes as the one frame of a message.
     */
    void sendBytes(const std::vector<uint8_t> &bytes)
    {
        // send without blocking
        std::vector<zmq::message_t> frames;
        frames.emplace_back(bytes.data(), bytes.size());
        REQUIRE(this->socket.send(frames, true) == Definitions::SocketStatusType::SENT);
    }

    /*
     * Send a join request and get its request id.
     */
    uint64_t sendJoin(const uint8_t version,
                      const uint32_t roomId,
                      const std::string &name,
                      const std::vector<uint8_t> &ticket = std::vector<uint8_t>())
    {
        // the body is the join request
        const ArenaMessages::JoinRequest joinRequest(version, roomId, name, ticket);
        REQUIRE(joinRequest.getValid());
        return this->send(ArenaDefinitions::fromArenaMessageType(
                              ArenaDefinitions::ArenaMessageType::JOIN_REQUEST),
                          joinRequest.getBytes());
    }

    /*
     * Send an input and get its request id.
     */
    uint64_t sendInput(const uint64_t sequence, const uint64_t tick, const uint8_t inputFlags)
    {
        // the body is the input
        const ArenaMessages::InputMessage inputMessage(sequence, tick, inputFlags);
        return this->send(ArenaDefinitions::fromArenaMessageType(
                              ArenaDefinitions::ArenaMessageType::INPUT),
                          inputMessage.getBytes());
    }

    /*
     * Send a NACK of a channel.
     */
    void sendNack(const ArenaDefinitions::ChannelType channelType, const uint64_t lastTick)
    {
        // the body is the NACK
        const ArenaMessages::NackMessage nackMessage(channelType, lastTick);
        [[maybe_unused]] const uint64_t requestId
            = this->send(ArenaDefinitions::fromArenaMessageType(
                             ArenaDefinitions::ArenaMessageType::NACK),
                         nackMessage.getBytes());
    }

    /*
     * Send a leave.
     */
    void sendLeave()
    {
        // the body is the empty array
        const ArenaMessages::LeaveMessage leaveMessage;
        [[maybe_unused]] const uint64_t requestId
            = this->send(ArenaDefinitions::fromArenaMessageType(
                             ArenaDefinitions::ArenaMessageType::LEAVE),
                         leaveMessage.getBytes());
    }

    /*
     * Send an application heartbeat.
     */
    void sendHeartbeat()
    {
        // the body is the heartbeat message
        const ControlMessages::HeartbeatMessage heartbeatMessage("mock", 1);
        [[maybe_unused]] const uint64_t requestId
            = this->send(Definitions::fromMessageType(Definitions::MessageType::HEARTBEAT),
                         heartbeatMessage.getBytes());
    }

    /*
     * Receive every waiting message and keep track of the envelopes and the snapshots.
     */
    void receiveAll()
    {
        // receive without blocking
        std::vector<zmq::message_t> frames;
        while (this->socket.receive(frames, true) == Definitions::SocketStatusType::RECEIVED) {
            if (frames.size() != 1) {
                continue;
            }
            Envelope::Envelope envelope;
            if (Envelope::readEnvelope(static_cast<const uint8_t *>(frames.at(0).data()),
                                       frames.at(0).size(),
                                       envelope)
                != Definitions::MessageStatusType::DECODED) {
                continue;
            }
            this->received.push_back(envelope);
            this->keepSnapshot(envelope);
        }
    }

    /*
     * Take the first envelope of a message type out of the received ones, get false when there is none.
     */
    [[nodiscard]] bool take(const ArenaDefinitions::ArenaMessageType arenaMessageType,
                            Envelope::Envelope &envelope)
    {
        // look for the type after the waiting messages
        this->receiveAll();
        for (std::deque<Envelope::Envelope>::iterator iterator = this->received.begin();
             iterator != this->received.end();
             ++iterator) {
            if (iterator->getMessageType()
                == ArenaDefinitions::fromArenaMessageType(arenaMessageType)) {
                envelope = *iterator;
                this->received.erase(iterator);
                return true;
            }
        }
        return false;
    }

    /*
     * Take the first error response out of the received envelopes, get false when there is none.
     */
    [[nodiscard]] bool takeError(Envelope::Envelope &envelope)
    {
        // look for the generic error type after the waiting messages
        this->receiveAll();
        for (std::deque<Envelope::Envelope>::iterator iterator = this->received.begin();
             iterator != this->received.end();
             ++iterator) {
            if (iterator->getMessageType()
                == Definitions::fromMessageType(Definitions::MessageType::ERROR_RESPONSE)) {
                envelope = *iterator;
                this->received.erase(iterator);
                return true;
            }
        }
        return false;
    }

    /*
     * Wait for the answer to a join and get its result.
     */
    [[nodiscard]] ArenaMessages::JoinResult getJoinResult(uint64_t &requestId)
    {
        // wait for the join response
        Envelope::Envelope envelope;
        const bool answered = TestSupport::waitFor([this, &envelope]() {
            return this->take(ArenaDefinitions::ArenaMessageType::JOIN_RESPONSE, envelope);
        });
        REQUIRE(answered);
        const ArenaMessages::JoinResponse joinResponse(envelope.getBody().data(),
                                                       envelope.getBody().size());
        REQUIRE(joinResponse.getValid());
        requestId = envelope.getRequestId();
        return joinResponse.getJoinResult();
    }

    /*
     * Get the number of received envelopes of a message type that are still waiting.
     */
    [[nodiscard]] size_t getReceivedCount(const ArenaDefinitions::ArenaMessageType arenaMessageType)
    {
        // count the type after the waiting messages
        this->receiveAll();
        const uint16_t messageType = ArenaDefinitions::fromArenaMessageType(arenaMessageType);
        return static_cast<size_t>(std::count_if(this->received.cbegin(),
                                                 this->received.cend(),
                                                 [messageType](const Envelope::Envelope &envelope) {
                                                     // envelope must be of the type
                                                     return envelope.getMessageType()
                                                            == messageType;
                                                 }));
    }

    /*
     * Close the socket.
     */
    void close()
    {
        // close in the thread of the test
        this->socket.close();
    }

public:
    /*
     * Get the tick of the latest snapshot of the player view.
     */
    [[nodiscard]] uint64_t getSnapshotTick() const
    {
        // expose the tick
        return this->snapshotTick;
    }

    /*
     * Get the latest input sequence that a snapshot acknowledged.
     */
    [[nodiscard]] uint64_t getAcknowledgedSequence() const
    {
        // expose the sequence
        return this->acknowledgedSequence;
    }

    /*
     * Get the number of keyframes of the player view that arrived.
     */
    [[nodiscard]] uint64_t getKeyframeCount() const
    {
        // expose the count
        return this->keyframeCount;
    }

    /*
     * Get the number of deltas of the player view that arrived.
     */
    [[nodiscard]] uint64_t getDeltaCount() const
    {
        // expose the count
        return this->deltaCount;
    }

    /*
     * Get the entity states of the latest keyframe of the player view.
     */
    [[nodiscard]] const std::vector<ArenaMessages::EntityState> &getKeyframeStates() const
    {
        // expose the states
        return this->keyframeStates;
    }

private:
    /*
     * Keep track of a snapshot of the player view.
     */
    void keepSnapshot(const Envelope::Envelope &envelope)
    {
        // a keyframe replaces the states
        if (envelope.getMessageType()
            == ArenaDefinitions::fromArenaMessageType(
                ArenaDefinitions::ArenaMessageType::PLAYER_KEYFRAME)) {
            const ArenaMessages::KeyframeMessage keyframeMessage(envelope.getBody().data(),
                                                                 envelope.getBody().size());
            REQUIRE(keyframeMessage.getValid());
            this->snapshotTick = keyframeMessage.getTick();
            this->acknowledgedSequence = keyframeMessage.getAcknowledgedSequence();
            this->keyframeStates = keyframeMessage.getEntityStates();
            ++this->keyframeCount;
            return;
        }

        // a delta moves the tick and the acknowledgement
        if (envelope.getMessageType()
            == ArenaDefinitions::fromArenaMessageType(
                ArenaDefinitions::ArenaMessageType::PLAYER_DELTA)) {
            const ArenaMessages::DeltaMessage deltaMessage(envelope.getBody().data(),
                                                           envelope.getBody().size());
            REQUIRE(deltaMessage.getValid());
            this->snapshotTick = deltaMessage.getTick();
            this->acknowledgedSequence = deltaMessage.getAcknowledgedSequence();
            ++this->deltaCount;
        }
    }

private:
    const std::vector<uint8_t> sessionId;    // session id, the routing id of the DEALER
    Socket::Socket socket;                   // DEALER of the player
    std::deque<Envelope::Envelope> received; // envelopes that nobody took yet
    uint64_t nextRequestId;                  // request id of the next message
    uint64_t snapshotTick;                   // tick of the latest snapshot
    uint64_t acknowledgedSequence;           // latest acknowledged input sequence
    uint64_t keyframeCount;                  // keyframes of the player view
    uint64_t deltaCount;                     // deltas of the player view
    std::vector<ArenaMessages::EntityState> keyframeStates; // states of the latest keyframe
};

} // namespace

class TestArenaCheats
{
public:
    /*
     * Arena cheats test fixture, a room node that demands tickets.
     */
    TestArenaCheats()
        : context()
        , mockClock(1000ms, 1700000000000ms)
        , ticketKey(Crypto::getRandomBytes(ArenaSettings::TICKET_KEY_SIZE))
        , roomNodeConfiguration()
        , roomServer(nullptr)
    {
        // initialize the configuration of a node with a ticket key on in-process endpoints
        this->roomNodeConfiguration.nodeId = 3;
        this->roomNodeConfiguration.commandEndpoint = TestSupport::getUniqueInprocEndpoint(
            "cheat-command");
        this->roomNodeConfiguration.snapshotEndpoint = TestSupport::getUniqueInprocEndpoint(
            "cheat-snapshot");
        this->roomNodeConfiguration.spectatorEndpoint = TestSupport::getUniqueInprocEndpoint(
            "cheat-spectator");
        this->roomNodeConfiguration.advertisedAddress = "127.0.0.1";
        this->roomNodeConfiguration.seed = 21;
        this->roomNodeConfiguration.roomCapacity = 4;
        this->roomNodeConfiguration.maximumRoomCount = 4;
        this->roomNodeConfiguration.ticketKey = this->ticketKey;
    }
    ~TestArenaCheats()
    {
        // close the room node before the context goes
        this->roomServer.reset(nullptr);
    }

    /*
     * Start the room node.
     */
    void startServer()
    {
        // the node starts its simulation
        this->roomServer.reset(
            new RoomServer::RoomServer(context, mockClock, "cheat room", roomNodeConfiguration));
        REQUIRE(this->roomServer->start());
    }

    /*
     * Get the statistics of the node.
     */
    [[nodiscard]] RoomServer::RoomServerStatistics getStatistics() const
    {
        // expose the counters
        return this->roomServer->getRoomServerStatistics();
    }

    /*
     * Issue a ticket for a name and an audience under a key.
     */
    [[nodiscard]] std::vector<uint8_t> getTicket(const std::vector<uint8_t> &key,
                                                 const std::string &name,
                                                 const std::string &audience) const
    {
        // the binding is the name
        const TokenAuthority::TokenAuthority issuer(mockClock,
                                                    key,
                                                    ArenaSettings::TICKET_LIFETIME_MSEC);
        TokenAuthority::Token token;
        REQUIRE(issuer.issue(name, audience, std::vector<uint8_t>(name.cbegin(), name.cend()), token)
                == TokenAuthority::TokenStatusType::VALID);
        return TokenAuthority::getTokenBytes(token);
    }

    /*
     * Issue a good ticket of the node for a name and a room.
     */
    [[nodiscard]] std::vector<uint8_t> getGoodTicket(const std::string &name,
                                                     const uint32_t roomId) const
    {
        // the audience names this node and the room
        return this->getTicket(this->ticketKey,
                               name,
                               ArenaMessages::getTicketAudience(roomNodeConfiguration.nodeId,
                                                                roomId));
    }

    /*
     * Join with a ticket and get the status of the answer.
     */
    [[nodiscard]] ArenaDefinitions::ArenaStatusType getJoinStatus(MockPlayer &player,
                                                                  const uint32_t roomId,
                                                                  const std::string &name,
                                                                  const std::vector<uint8_t> &ticket)
    {
        // send the join and wait for the answer to this request
        const uint64_t requestId = player.sendJoin(ArenaDefinitions::ARENA_PROTOCOL_VERSION,
                                                   roomId,
                                                   name,
                                                   ticket);
        uint64_t answeredRequestId = 0;
        const ArenaMessages::JoinResult joinResult = player.getJoinResult(answeredRequestId);
        REQUIRE(answeredRequestId == requestId);
        return joinResult.arenaStatusType;
    }

    /*
     * Run the ticks of the room node, up to the catch-up ticks of one wake-up at a time.
     */
    void advanceTicks(const size_t tickCount)
    {
        // every period of the clock is one tick, a wake-up runs up to the catch-up ticks
        size_t remainingCount = tickCount;
        while (remainingCount > 0) {
            const size_t stepCount = std::min(remainingCount,
                                              static_cast<size_t>(
                                                  ArenaSettings::MAXIMUM_CATCH_UP_TICKS));
            const uint64_t expectedTickCount = this->getStatistics().simulationStatistics.tickCount
                                               + stepCount;
            mockClock.advanceTime(ArenaSettings::TICK_PERIOD_MSEC * static_cast<int64_t>(stepCount));
            REQUIRE(TestSupport::waitFor([this, expectedTickCount]() {
                return this->getStatistics().simulationStatistics.tickCount >= expectedTickCount;
            }));
            remainingCount -= stepCount;
        }
    }

    // delete copy and move operators
    TestArenaCheats(const TestArenaCheats &other) = delete;
    TestArenaCheats &operator=(const TestArenaCheats &other) = delete;
    TestArenaCheats(TestArenaCheats &&other) noexcept = delete;
    TestArenaCheats &operator=(TestArenaCheats &&other) noexcept = delete;

protected:
    Context::Context context;             // context of the node and the players
    MockClock::MockClock mockClock;       // clock that the test moves
    const std::vector<uint8_t> ticketKey; // key of the tickets of the node
    RoomSimulation::RoomNodeConfiguration roomNodeConfiguration; // configuration of the node
    std::unique_ptr<RoomServer::RoomServer> roomServer;          // node under test
};

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: a join without a ticket is refused",
                 "[ArenaCheats][testTicket]")
{
    // the node demands a ticket
    startServer();
    MockPlayer player(context, 1);
    REQUIRE(player.open(roomServer->getCommandEndpoint()));
    REQUIRE(getJoinStatus(player, 1, "ada", std::vector<uint8_t>())
            == ArenaDefinitions::ArenaStatusType::TICKET_REQUIRED);
    REQUIRE(getStatistics().sessionCount == static_cast<uint64_t>(0));

    // the same name with a good ticket gets the seat
    REQUIRE(getJoinStatus(player, 1, "ada", getGoodTicket("ada", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    REQUIRE(getStatistics().sessionCount == static_cast<uint64_t>(1));
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: a replayed ticket gives TICKET_REUSED",
                 "[ArenaCheats][testTicket]")
{
    // one player uses the ticket
    startServer();
    MockPlayer first(context, 1);
    MockPlayer second(context, 2);
    REQUIRE(first.open(roomServer->getCommandEndpoint()));
    REQUIRE(second.open(roomServer->getCommandEndpoint()));
    const std::vector<uint8_t> ticket = getGoodTicket("ada", 1);
    REQUIRE(getJoinStatus(first, 1, "ada", ticket) == ArenaDefinitions::ArenaStatusType::ACCEPTED);

    // another session shows a copy of the ticket, it is refused and the first seat stays
    REQUIRE(getJoinStatus(second, 1, "ada", ticket)
            == ArenaDefinitions::ArenaStatusType::TICKET_REUSED);
    REQUIRE(getStatistics().reusedTicketCount == static_cast<uint64_t>(1));
    REQUIRE(getStatistics().sessionCount == static_cast<uint64_t>(1));
    REQUIRE(getStatistics().simulationStatistics.playerCount == static_cast<uint64_t>(1));

    // the first player leaves and the ticket is still used up
    first.sendLeave();
    REQUIRE(TestSupport::waitFor(
        [this]() { return getStatistics().sessionCount == static_cast<uint64_t>(0); }));
    REQUIRE(getJoinStatus(second, 1, "ada", ticket)
            == ArenaDefinitions::ArenaStatusType::TICKET_REUSED);
    REQUIRE(getJoinStatus(second, 1, "ada", getGoodTicket("ada", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: a full nonce table refuses new tickets until the used ones expire",
                 "[ArenaCheats][testTicket]")
{
    // a node that remembers two ticket nonces seats two players
    static constexpr size_t usedTicketCount = 2;
    roomNodeConfiguration.maximumUsedTicketCount = usedTicketCount;
    startServer();
    MockPlayer first(context, 1);
    MockPlayer second(context, 2);
    MockPlayer third(context, 3);
    REQUIRE(first.open(roomServer->getCommandEndpoint()));
    REQUIRE(second.open(roomServer->getCommandEndpoint()));
    REQUIRE(third.open(roomServer->getCommandEndpoint()));
    const std::vector<uint8_t> firstTicket = getGoodTicket("ada", 1);
    REQUIRE(getJoinStatus(first, 1, "ada", firstTicket)
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    REQUIRE(getJoinStatus(second, 1, "bob", getGoodTicket("bob", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);

    // a third good ticket finds the table full and gets no seat
    REQUIRE(getJoinStatus(third, 1, "eve", getGoodTicket("eve", 1))
            == ArenaDefinitions::ArenaStatusType::NODE_FULL);
    REQUIRE(getStatistics().sessionCount == static_cast<uint64_t>(2));

    // a leave frees the seat but not the nonce, the ticket stays used until it expires
    first.sendLeave();
    REQUIRE(TestSupport::waitFor(
        [this]() { return getStatistics().sessionCount == static_cast<uint64_t>(1); }));
    REQUIRE(getJoinStatus(third, 1, "eve", getGoodTicket("eve", 1))
            == ArenaDefinitions::ArenaStatusType::NODE_FULL);

    // once the used tickets expired, their nonces go and a fresh ticket gets the seat
    mockClock.advanceTime(ArenaSettings::TICKET_LIFETIME_MSEC + 1000ms);
    REQUIRE(getJoinStatus(third, 1, "eve", getGoodTicket("eve", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);

    // the forgotten nonce lets no replay in, its ticket is expired
    REQUIRE(getJoinStatus(first, 1, "ada", firstTicket)
            == ArenaDefinitions::ArenaStatusType::TICKET_EXPIRED);
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: forged tickets are refused",
                 "[ArenaCheats][testTicket]")
{
    startServer();
    MockPlayer player(context, 1);
    REQUIRE(player.open(roomServer->getCommandEndpoint()));
    const std::string audience = ArenaMessages::getTicketAudience(roomNodeConfiguration.nodeId, 1);

    // a ticket under another key
    const std::vector<uint8_t> otherKey = Crypto::getRandomBytes(ArenaSettings::TICKET_KEY_SIZE);
    REQUIRE(getJoinStatus(player, 1, "ada", getTicket(otherKey, "ada", audience))
            == ArenaDefinitions::ArenaStatusType::TICKET_INVALID);

    // random bytes and one byte of a good ticket changed, in the authenticator and in the middle
    REQUIRE(getJoinStatus(player, 1, "ada", Crypto::getRandomBytes(80))
            == ArenaDefinitions::ArenaStatusType::TICKET_INVALID);
    std::vector<uint8_t> tampered = getGoodTicket("ada", 1);
    tampered.at(tampered.size() - 1) ^= 0x01;
    REQUIRE(getJoinStatus(player, 1, "ada", tampered)
            == ArenaDefinitions::ArenaStatusType::TICKET_INVALID);
    tampered = getGoodTicket("ada", 1);
    tampered.at(tampered.size() / 2) ^= 0x01;
    REQUIRE(getJoinStatus(player, 1, "ada", tampered)
            == ArenaDefinitions::ArenaStatusType::TICKET_INVALID);

    // a good ticket of another player does not carry the name of this one
    REQUIRE(getJoinStatus(player, 1, "eve", getGoodTicket("ada", 1))
            == ArenaDefinitions::ArenaStatusType::TICKET_INVALID);

    // nothing was seated and every refusal was counted, a forged ticket does not use a nonce up
    REQUIRE(getStatistics().refusedTicketCount == static_cast<uint64_t>(5));
    REQUIRE(getStatistics().sessionCount == static_cast<uint64_t>(0));
    REQUIRE(getJoinStatus(player, 1, "ada", getGoodTicket("ada", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: an expired ticket is refused",
                 "[ArenaCheats][testTicket]")
{
    // a ticket that waits longer than its lifetime
    startServer();
    MockPlayer player(context, 1);
    REQUIRE(player.open(roomServer->getCommandEndpoint()));
    const std::vector<uint8_t> ticket = getGoodTicket("ada", 1);
    mockClock.advanceTime(ArenaSettings::TICKET_LIFETIME_MSEC + 1000ms);
    REQUIRE(getJoinStatus(player, 1, "ada", ticket)
            == ArenaDefinitions::ArenaStatusType::TICKET_EXPIRED);
    REQUIRE(getStatistics().refusedTicketCount == static_cast<uint64_t>(1));

    // a fresh ticket works
    REQUIRE(getJoinStatus(player, 1, "ada", getGoodTicket("ada", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: a ticket for another room or node is refused",
                 "[ArenaCheats][testTicket]")
{
    startServer();
    MockPlayer player(context, 1);
    REQUIRE(player.open(roomServer->getCommandEndpoint()));

    const std::string name = "ada";
    const std::string otherNodeAudience
        = ArenaMessages::getTicketAudience(roomNodeConfiguration.nodeId + 1, 1);

    // a ticket for room 2 does not open room 1, and one for another node does not open this node
    REQUIRE(getJoinStatus(player, 1, "ada", getGoodTicket("ada", 2))
            == ArenaDefinitions::ArenaStatusType::TICKET_INVALID);
    REQUIRE(getJoinStatus(player, 1, name, getTicket(ticketKey, name, otherNodeAudience))
            == ArenaDefinitions::ArenaStatusType::TICKET_INVALID);

    // the ticket of the lobby for the lobby itself, a node token, is no join ticket either
    REQUIRE(getJoinStatus(player, 1, "ada", getTicket(ticketKey, "ada", "arena.lobby"))
            == ArenaDefinitions::ArenaStatusType::TICKET_INVALID);
    REQUIRE(getStatistics().refusedTicketCount == static_cast<uint64_t>(3));
    REQUIRE(getStatistics().sessionCount == static_cast<uint64_t>(0));
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: inputs from the future are refused and counted",
                 "[ArenaCheats][testSpeedHack]")
{
    // a player is seated and sees its first keyframe
    startServer();
    MockPlayer player(context, 1);
    REQUIRE(player.open(roomServer->getCommandEndpoint()));
    REQUIRE(getJoinStatus(player, 1, "ada", getGoodTicket("ada", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    advanceTicks(2);
    REQUIRE(TestSupport::waitFor([&player]() {
        player.receiveAll();
        return player.getKeyframeCount() >= static_cast<uint64_t>(1);
    }));

    // five inputs beyond the lead of the room, to move ahead of the clock
    static constexpr uint64_t futureCount = 5;
    for (uint64_t sequence = 1; sequence <= futureCount; ++sequence) {
        player.sendInput(sequence,
                         player.getSnapshotTick() + ArenaSettings::MAXIMUM_INPUT_LEAD_TICKS + 20
                             + sequence,
                         ArenaDefinitions::INPUT_RIGHT);
    }
    REQUIRE(TestSupport::waitFor([this]() {
        return getStatistics().simulationStatistics.refusedInputCount == futureCount;
    }));

    // the player did not move and no input was acknowledged
    advanceTicks(3);
    player.receiveAll();
    REQUIRE(player.getAcknowledgedSequence() == static_cast<uint64_t>(0));
    REQUIRE(getStatistics().kickCount == static_cast<uint64_t>(0));
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: a speed hacker walks no farther than an honest player",
                 "[ArenaCheats][testSpeedHack]")
{
    // the same room twice, an honest walker and a walker that sends many inputs for each tick and future ones
    Room::Room honestRoom(1, 5, 4);
    Room::Room hackerRoom(1, 5, 4);
    uint16_t honestId = 0;
    uint16_t hackerId = 0;
    REQUIRE(honestRoom.addPlayer("ada", 1700000000000ms, honestId)
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    REQUIRE(hackerRoom.addPlayer("ada", 1700000000000ms, hackerId)
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    uint64_t honestSequence = 1;
    uint64_t hackerSequence = 1;
    std::vector<Room::RoomPacket> ignoredPackets;
    static constexpr size_t tickCount = 20;
    for (size_t index = 0; index < tickCount; ++index) {
        REQUIRE(honestRoom.addInput(honestId,
                                    ArenaMessages::InputMessage(honestSequence,
                                                                honestRoom.getTick() + 1,
                                                                ArenaDefinitions::INPUT_RIGHT))
                == ArenaDefinitions::InputVerdictType::ACCEPTED);
        ++honestSequence;
        REQUIRE(hackerRoom.addInput(hackerId,
                                    ArenaMessages::InputMessage(hackerSequence,
                                                                hackerRoom.getTick() + 1,
                                                                ArenaDefinitions::INPUT_RIGHT))
                == ArenaDefinitions::InputVerdictType::ACCEPTED);
        ++hackerSequence;
        for (size_t extra = 0; extra < 4; ++extra) {
            REQUIRE(hackerRoom.addInput(hackerId,
                                        ArenaMessages::InputMessage(hackerSequence,
                                                                    hackerRoom.getTick() + 1,
                                                                    ArenaDefinitions::INPUT_RIGHT))
                    != ArenaDefinitions::InputVerdictType::ACCEPTED);
            ++hackerSequence;
            REQUIRE(hackerRoom.addInput(hackerId,
                                        ArenaMessages::InputMessage(
                                            hackerSequence,
                                            hackerRoom.getTick() + 1
                                                + ArenaSettings::MAXIMUM_INPUT_LEAD_TICKS + 5,
                                            ArenaDefinitions::INPUT_RIGHT))
                    == ArenaDefinitions::InputVerdictType::TOO_EARLY);
            ++hackerSequence;
        }
        honestRoom.step(1700000000000ms, ignoredPackets);
        hackerRoom.step(1700000000000ms, ignoredPackets);
    }

    // both stand at the same place
    World::Entity honestEntity;
    World::Entity hackerEntity;
    REQUIRE(honestRoom.getWorld().getEntity(honestId, honestEntity));
    REQUIRE(hackerRoom.getWorld().getEntity(hackerId, hackerEntity));
    REQUIRE(hackerEntity.positionX == honestEntity.positionX);
    REQUIRE(hackerEntity.positionY == honestEntity.positionY);
    REQUIRE(honestRoom.getChecksum() == hackerRoom.getChecksum());
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: an input flood is rate limited, then kicked and banned",
                 "[ArenaCheats][testFlood]")
{
    // two players, one of them floods the node without a tick between the messages
    startServer();
    MockPlayer flooder(context, 1);
    MockPlayer honest(context, 2);
    REQUIRE(flooder.open(roomServer->getCommandEndpoint()));
    REQUIRE(honest.open(roomServer->getCommandEndpoint()));
    REQUIRE(getJoinStatus(flooder, 1, "mallory", getGoodTicket("mallory", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    REQUIRE(getJoinStatus(honest, 1, "ada", getGoodTicket("ada", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    static constexpr uint64_t floodCount = 200;
    for (uint64_t sequence = 1; sequence <= floodCount; ++sequence) {
        flooder.sendInput(sequence, 1, ArenaDefinitions::INPUT_RIGHT);
    }

    // the node dropped what is above the burst, then kicked the flooder for good
    Envelope::Envelope kickEnvelope;
    REQUIRE(TestSupport::waitFor([&flooder, &kickEnvelope]() {
        return flooder.take(ArenaDefinitions::ArenaMessageType::KICK, kickEnvelope);
    }));
    const ArenaMessages::KickMessage kickMessage(kickEnvelope.getBody().data(),
                                                 kickEnvelope.getBody().size());
    REQUIRE(kickMessage.getKickReasonType() == ArenaDefinitions::KickReasonType::FLOODING);
    REQUIRE(getStatistics().rateLimitedCount
            >= static_cast<uint64_t>(ArenaSettings::KICK_REJECTED_INPUT_COUNT));
    REQUIRE(getStatistics().kickCount == static_cast<uint64_t>(1));
    REQUIRE(getStatistics().sessionCount == static_cast<uint64_t>(1));
    REQUIRE(TestSupport::waitFor([this]() {
        return getStatistics().simulationStatistics.playerCount == static_cast<uint64_t>(1);
    }));

    // the name is banned even with a new ticket and a new session id
    MockPlayer returning(context, 3);
    REQUIRE(returning.open(roomServer->getCommandEndpoint()));
    REQUIRE(getJoinStatus(returning, 1, "mallory", getGoodTicket("mallory", 1))
            == ArenaDefinitions::ArenaStatusType::BANNED);
    REQUIRE(getStatistics().bannedJoinCount == static_cast<uint64_t>(1));

    // another name is welcome and the ban ends after the ban period
    REQUIRE(getJoinStatus(returning, 1, "grace", getGoodTicket("grace", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    mockClock.advanceTime(ArenaSettings::BAN_PERIOD_MSEC + ArenaSettings::TICK_PERIOD_MSEC);
    MockPlayer later(context, 4);
    REQUIRE(later.open(roomServer->getCommandEndpoint()));
    REQUIRE(getJoinStatus(later, 1, "mallory", getGoodTicket("mallory", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: a player whose inputs the room keeps refusing is kicked and banned",
                 "[ArenaCheats][testCheating]")
{
    // a player is seated in room 1
    startServer();
    MockPlayer cheater(context, 1);
    REQUIRE(cheater.open(roomServer->getCommandEndpoint()));
    REQUIRE(getJoinStatus(cheater, 1, "mallory", getGoodTicket("mallory", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    advanceTicks(1);

    // inputs for ticks far ahead, one a refill period, so the rate limit never drops one
    static constexpr uint64_t futureTick = 1000000;
    for (uint64_t sequence = 1; sequence <= ArenaSettings::KICK_REJECTED_INPUT_COUNT; ++sequence) {
        mockClock.advanceTime(ArenaSettings::INPUT_REFILL_PERIOD_MSEC);
        [[maybe_unused]] const uint64_t requestId = cheater.sendInput(sequence,
                                                                      futureTick + sequence,
                                                                      ArenaDefinitions::INPUT_RIGHT);
        REQUIRE(TestSupport::waitFor([this, sequence]() {
            return getStatistics().simulationStatistics.refusedInputCount >= sequence;
        }));
    }

    // the room kicks the player for cheating, not for flooding
    Envelope::Envelope kickEnvelope;
    REQUIRE(TestSupport::waitFor([&cheater, &kickEnvelope]() {
        return cheater.take(ArenaDefinitions::ArenaMessageType::KICK, kickEnvelope);
    }));
    const ArenaMessages::KickMessage kickMessage(kickEnvelope.getBody().data(),
                                                 kickEnvelope.getBody().size());
    REQUIRE(kickMessage.getKickReasonType() == ArenaDefinitions::KickReasonType::CHEATING);
    REQUIRE(getStatistics().rateLimitedCount == static_cast<uint64_t>(0));
    REQUIRE(getStatistics().kickCount == static_cast<uint64_t>(1));
    REQUIRE(getStatistics().simulationStatistics.kickCount == static_cast<uint64_t>(1));
    REQUIRE(getStatistics().simulationStatistics.refusedInputCount
            == static_cast<uint64_t>(ArenaSettings::KICK_REJECTED_INPUT_COUNT));
    REQUIRE(TestSupport::waitFor([this]() {
        return getStatistics().sessionCount == static_cast<uint64_t>(0)
               && getStatistics().simulationStatistics.playerCount == static_cast<uint64_t>(0);
    }));

    // the name is banned even with a new ticket and a new session id
    MockPlayer returning(context, 2);
    REQUIRE(returning.open(roomServer->getCommandEndpoint()));
    REQUIRE(getJoinStatus(returning, 1, "mallory", getGoodTicket("mallory", 1))
            == ArenaDefinitions::ArenaStatusType::BANNED);
    REQUIRE(getStatistics().bannedJoinCount == static_cast<uint64_t>(1));
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: a steady honest rate is never limited",
                 "[ArenaCheats][testFlood]")
{
    // an honest client sends one input for each tick for many ticks
    startServer();
    MockPlayer player(context, 1);
    REQUIRE(player.open(roomServer->getCommandEndpoint()));
    REQUIRE(getJoinStatus(player, 1, "ada", getGoodTicket("ada", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    advanceTicks(1);
    static constexpr uint64_t inputCount = 100;
    for (uint64_t sequence = 1; sequence <= inputCount; ++sequence) {
        player.sendInput(sequence, player.getSnapshotTick() + 2, ArenaDefinitions::INPUT_UP);
        advanceTicks(1);
        player.receiveAll();
    }
    REQUIRE(getStatistics().rateLimitedCount == static_cast<uint64_t>(0));
    REQUIRE(getStatistics().kickCount == static_cast<uint64_t>(0));
    REQUIRE(getStatistics().sessionCount == static_cast<uint64_t>(1));
}

TEST_CASE_METHOD(TestArenaCheats,
                 "Arena cheats: an empty-prefix subscriber sees no player or projectile",
                 "[ArenaCheats][testInterest]")
{
    // a room with two players on a node
    startServer();
    MockPlayer first(context, 1);
    MockPlayer second(context, 2);
    REQUIRE(first.open(roomServer->getCommandEndpoint()));
    REQUIRE(second.open(roomServer->getCommandEndpoint()));
    REQUIRE(getJoinStatus(first, 1, "ada", getGoodTicket("ada", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);
    REQUIRE(getJoinStatus(second, 1, "bob", getGoodTicket("bob", 1))
            == ArenaDefinitions::ArenaStatusType::ACCEPTED);

    // an outsider subscribes to everything on the snapshot endpoint, no ticket and no session
    Socket::Socket outsider(context, Definitions::SocketType::SUB, "outsider");
    REQUIRE(outsider.open() == Definitions::SocketStatusType::OPENED);
    REQUIRE(outsider.connect(roomServer->getSnapshotEndpoint())
            == Definitions::SocketStatusType::CONNECTED);
    REQUIRE(outsider.subscribe("") == Definitions::SocketStatusType::OPENED);

    // the players fire and move while the outsider listens for a few keyframe intervals
    std::vector<zmq::message_t> frames;
    size_t keyframeCount = 0;
    size_t rosterCount = 0;
    size_t deltaCount = 0;
    size_t pickupCount = 0;
    const size_t tickCount = ArenaSettings::KEYFRAME_INTERVAL_TICKS * 3;
    for (size_t index = 0; index < tickCount; ++index) {
        first.receiveAll();
        second.receiveAll();
        const uint64_t tick = first.getSnapshotTick() + 1;
        first.sendInput(index + 1,
                        tick,
                        index % 2 == 0 ? ArenaDefinitions::INPUT_FIRE
                                       : ArenaDefinitions::INPUT_RIGHT);
        second.sendInput(index + 1,
                         tick,
                         index % 3 == 0 ? ArenaDefinitions::INPUT_FIRE
                                        : ArenaDefinitions::INPUT_LEFT);
        advanceTicks(1);
        while (outsider.receive(frames, true) == Definitions::SocketStatusType::RECEIVED) {
            REQUIRE(frames.size() == static_cast<size_t>(2));
            Envelope::Envelope envelope;
            REQUIRE(Envelope::readEnvelope(static_cast<const uint8_t *>(frames.at(1).data()),
                                           frames.at(1).size(),
                                           envelope)
                    == Definitions::MessageStatusType::DECODED);
            const uint16_t messageType = envelope.getMessageType();
            if (messageType
                == ArenaDefinitions::fromArenaMessageType(
                    ArenaDefinitions::ArenaMessageType::ROOM_KEYFRAME)) {
                const ArenaMessages::KeyframeMessage keyframeMessage(envelope.getBody().data(),
                                                                     envelope.getBody().size());
                REQUIRE(keyframeMessage.getValid());
                ++keyframeCount;
                for (size_t entityIndex = 0; entityIndex < keyframeMessage.getEntityStates().size();
                     ++entityIndex) {
                    const ArenaDefinitions::EntityKindType entityKindType
                        = keyframeMessage.getEntityStates().at(entityIndex).entityKindType;
                    REQUIRE(entityKindType == ArenaDefinitions::EntityKindType::PICKUP);
                    ++pickupCount;
                }
            } else if (messageType
                       == ArenaDefinitions::fromArenaMessageType(
                           ArenaDefinitions::ArenaMessageType::ROOM_DELTA)) {
                const ArenaMessages::DeltaMessage deltaMessage(envelope.getBody().data(),
                                                               envelope.getBody().size());
                REQUIRE(deltaMessage.getValid());
                ++deltaCount;
                for (size_t changeIndex = 0; changeIndex < deltaMessage.getEntityChanges().size();
                     ++changeIndex) {
                    const ArenaMessages::EntityChange &entityChange
                        = deltaMessage.getEntityChanges().at(changeIndex);
                    if ((entityChange.changeMask & ArenaDefinitions::CHANGE_KIND) != 0) {
                        REQUIRE(entityChange.entityState.entityKindType
                                == ArenaDefinitions::EntityKindType::PICKUP);
                    }
                }
            } else {
                REQUIRE(messageType
                        == ArenaDefinitions::fromArenaMessageType(
                            ArenaDefinitions::ArenaMessageType::ROSTER));
                const ArenaMessages::RosterMessage rosterMessage(envelope.getBody().data(),
                                                                 envelope.getBody().size());
                REQUIRE(rosterMessage.getValid());
                REQUIRE(rosterMessage.getRosterEntries().size() == static_cast<size_t>(2));
                ++rosterCount;
            }
        }
    }

    // the outsider saw the room, and only its public part
    REQUIRE(keyframeCount >= static_cast<size_t>(1));
    REQUIRE(rosterCount >= static_cast<size_t>(1));
    REQUIRE(deltaCount >= static_cast<size_t>(1));
    REQUIRE(pickupCount >= static_cast<size_t>(1));
}
