#include "../include/BrokerPair.h"

namespace netcom::BrokerPair {

std::string_view fromPairRoleType([[maybe_unused]] const PairRoleType pairRoleType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

PairRoleType toPairRoleType([[maybe_unused]] const std::string_view pairRoleType)
{
    // NETCOM_STUB
    return PairRoleType::UNKNOWN;
}

std::string_view fromPairEventType([[maybe_unused]] const PairEventType pairEventType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

PairEventType toPairEventType([[maybe_unused]] const std::string_view pairEventType)
{
    // NETCOM_STUB
    return PairEventType::UNKNOWN;
}

std::string_view fromPairResultType([[maybe_unused]] const PairResultType pairResultType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

PairResultType toPairResultType([[maybe_unused]] const std::string_view pairResultType)
{
    // NETCOM_STUB
    return PairResultType::UNKNOWN;
}

BrokerPair::BrokerPair(Context::Context &context,
                       const Clock::Clock &clock,
                       const PairRoleType pairRoleType,
                       const std::string_view brokerName)
    : SubscriberHandler::SubscriberHandler()
    , clock(clock)
    , pairRoleType(pairRoleType)
    , brokerName(brokerName)
    , publisher(context, clock, "jobq-peer-state", Definitions::SocketType::PUB, false)
    , subscriber(context, *this, "jobq-peer", false)
    , subscriberIndex(0)
    , opened(false)
    , pairStateType(JobqDefinitions::PairStateType::UNKNOWN)
    , fatal(false)
    , peerSeenTime(std::chrono::milliseconds::zero())
    , lastPublishTime(std::chrono::milliseconds::zero())
{
    // NETCOM_STUB
}

BrokerPair::~BrokerPair()
{
    // NETCOM_STUB
}

bool BrokerPair::open([[maybe_unused]] Reactor::Reactor &reactor,
                      [[maybe_unused]] const std::string &stateEndpoint,
                      [[maybe_unused]] const std::string &peerEndpoint,
                      [[maybe_unused]] const SocketOptions::SocketOptions &publisherOptions,
                      [[maybe_unused]] const SocketOptions::SocketOptions &subscriberOptions)
{
    // NETCOM_STUB
    return false;
}

void BrokerPair::close()
{
    // NETCOM_STUB
}

bool BrokerPair::getOwnSocket([[maybe_unused]] const size_t socketIndex) const
{
    // NETCOM_STUB
    return false;
}

void BrokerPair::onReceivedMessage([[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

PairResultType BrokerPair::onClientRequest(
    [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return PairResultType::UNKNOWN;
}

PairResultType BrokerPair::handleEvent([[maybe_unused]] const PairEventType pairEventType,
                                       [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return PairResultType::UNKNOWN;
}

void BrokerPair::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void BrokerPair::onReceivedPublication([[maybe_unused]] const std::string &topic,
                                       [[maybe_unused]] const Envelope::Envelope &envelope)
{
    // NETCOM_STUB
}

void BrokerPair::onReceivedGap([[maybe_unused]] const std::string &topic,
                               [[maybe_unused]] const uint64_t firstMissing,
                               [[maybe_unused]] const uint64_t lastMissing)
{
    // NETCOM_STUB
}

JobqDefinitions::PairStateType BrokerPair::getPairStateType() const
{
    // NETCOM_STUB
    return JobqDefinitions::PairStateType::UNKNOWN;
}

PairRoleType BrokerPair::getPairRoleType() const
{
    // NETCOM_STUB
    return PairRoleType::UNKNOWN;
}

bool BrokerPair::getActive() const
{
    // NETCOM_STUB
    return false;
}

bool BrokerPair::getFatal() const
{
    // NETCOM_STUB
    return false;
}

std::chrono::milliseconds BrokerPair::getPeerSeenTime() const
{
    // NETCOM_STUB
    return std::chrono::milliseconds::zero();
}

std::string BrokerPair::getStateEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

void BrokerPair::setPairStateType([[maybe_unused]] const JobqDefinitions::PairStateType pairStateType)
{
    // NETCOM_STUB
}

bool BrokerPair::getPeerSilent([[maybe_unused]] const std::chrono::milliseconds currentTime) const
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::BrokerPair
