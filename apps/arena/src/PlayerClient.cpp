#include "../include/PlayerClient.h"

namespace netcom::PlayerClient {

PlayerClient::PlayerClient(Context::Context &context,
                           const Clock::Clock &clock,
                           const std::string_view name,
                           const PlayerConfiguration &playerConfiguration)
    : context(context)
    , clock(clock)
    , name(name)
    , playerConfiguration(playerConfiguration)
    , reactor(*this, clock)
    , sessionSocket(context, Definitions::SocketType::DEALER, name)
    , snapshotSocket(context, Definitions::SocketType::SUB, name)
    , lobbyClient(nullptr)
    , terminal()
    , arenaView()
    , world(0)
    , retryPolicy(playerConfiguration.seed)
    , traceStream()
    , sessionId()
    , matchResult()
    , joinResult()
    , roomKeyframeStates()
    , playerKeyframeStates()
    , roomKeyframeTick(0)
    , playerKeyframeTick(0)
    , timedSnapshots()
    , publicStates()
    , pendingInputs()
    , predictedEntity()
    , inputFlags(0)
    , keyReleaseTime(std::chrono::milliseconds::zero())
    , nextSequence(1)
    , lastInputTick(0)
    , attempt(0)
    , firstAttemptTime(std::chrono::milliseconds::zero())
    , nextAttemptTime(std::chrono::milliseconds::zero())
    , lastReceivedTime(std::chrono::milliseconds::zero())
    , lastSentTime(std::chrono::milliseconds::zero())
    , lastNackTime(std::chrono::milliseconds::zero())
    , nextRenderTime(std::chrono::milliseconds::zero())
    , joinTime(std::chrono::milliseconds::zero())
    , lobbyRequestId(0)
    , secondByteCount(0)
    , secondStartTime(std::chrono::milliseconds::zero())
    , retryReportSet(false)
    , retryReport()
    , playerStatistics()
    , sessionIndex(0)
    , snapshotIndex(0)
    , lobbyIndex(0)
{
    // NETCOM_STUB
}

PlayerClient::~PlayerClient()
{
    // NETCOM_STUB
}

bool PlayerClient::start()
{
    // NETCOM_STUB
    return false;
}

Poller::PollStatusType PlayerClient::runOnce([[maybe_unused]] const std::chrono::milliseconds timeout)
{
    // NETCOM_STUB
    return Poller::PollStatusType::UNKNOWN;
}

void PlayerClient::setInputFlags([[maybe_unused]] const uint8_t inputFlags)
{
    // NETCOM_STUB
}

bool PlayerClient::sendInputForTick([[maybe_unused]] const uint64_t tick,
                                    [[maybe_unused]] const uint8_t inputFlags)
{
    // NETCOM_STUB
    return false;
}

void PlayerClient::leave()
{
    // NETCOM_STUB
}

void PlayerClient::close()
{
    // NETCOM_STUB
}

ArenaDefinitions::ClientStateType PlayerClient::getClientStateType() const
{
    // NETCOM_STUB
    return ArenaDefinitions::ClientStateType::UNKNOWN;
}

bool PlayerClient::getActive() const
{
    // NETCOM_STUB
    return false;
}

PlayerStatistics PlayerClient::getPlayerStatistics() const
{
    // NETCOM_STUB
    return PlayerStatistics();
}

bool PlayerClient::getRetryReport([[maybe_unused]] RetryReport::RetryReport &retryReport) const
{
    // NETCOM_STUB
    return false;
}

uint64_t PlayerClient::getEstimatedTick(
    [[maybe_unused]] const std::chrono::milliseconds currentTime) const
{
    // NETCOM_STUB
    return 0;
}

bool PlayerClient::getOwnEntity([[maybe_unused]] World::Entity &entity) const
{
    // NETCOM_STUB
    return false;
}

std::vector<ArenaMessages::EntityState> PlayerClient::getRenderedStates(
    [[maybe_unused]] const std::chrono::milliseconds currentTime) const
{
    // NETCOM_STUB
    return std::vector<ArenaMessages::EntityState>();
}

std::vector<std::string> PlayerClient::getFrameLines() const
{
    // NETCOM_STUB
    return std::vector<std::string>();
}

void PlayerClient::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                     [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void PlayerClient::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void PlayerClient::onReceivedResponse([[maybe_unused]] const uint64_t requestId,
                                      [[maybe_unused]] const uint16_t messageType,
                                      [[maybe_unused]] const std::vector<uint8_t> &body)
{
    // NETCOM_STUB
}

void PlayerClient::onReceivedRetryReport([[maybe_unused]] const RetryReport::RetryReport &retryReport)
{
    // NETCOM_STUB
}

bool PlayerClient::joinRoom([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return false;
}

void PlayerClient::handleSessionMessage([[maybe_unused]] const std::vector<uint8_t> &bytes,
                                        [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void PlayerClient::handleRoomMessage([[maybe_unused]] const std::vector<uint8_t> &bytes,
                                     [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void PlayerClient::reconcile([[maybe_unused]] const World::Entity &acknowledgedEntity,
                             [[maybe_unused]] const uint64_t acknowledgedSequence)
{
    // NETCOM_STUB
}

void PlayerClient::rejoin([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void PlayerClient::readKeys([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void PlayerClient::render([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::PlayerClient
