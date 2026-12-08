#include "../include/RegistryMirror.h"

namespace netcom::RegistryMirror {

RegistryMirror::RegistryMirror(Context::Context &context,
                               const Clock::Clock &clock,
                               const std::string_view name,
                               const std::string &snapshotEndpoint,
                               const std::string &updateEndpoint,
                               const std::string_view prefix,
                               const uint32_t seed)
    : GenericWorker::GenericWorker(context, clock, name)
    , SubscriberHandler::SubscriberHandler()
    , RequestHandler::RequestHandler()
    , snapshotEndpoint(snapshotEndpoint)
    , updateEndpoint(updateEndpoint)
    , prefix(prefix)
    , subscriber()
    , requestClient()
    , retryPolicy(seed)
    , subscriberIndex(0)
    , requestIndex(0)
    , entries()
    , keptUpdates()
    , lastKey()
    , snapshotSequence(0)
    , snapshotRunning(false)
    , resyncAttempt(0)
    , nextResyncTime(std::chrono::milliseconds::zero())
    , lastHeardTime(std::chrono::milliseconds::zero())
    , stateMutex()
    , sharedEntries()
    , mirrorStatistics()
    , lastRetryReportText()
{
    // NETCOM_STUB
}

RegistryMirror::~RegistryMirror()
{
    // stop the thread while the members still exist
    this->stop();
}

std::vector<FleetMessages::RegistryEntry> RegistryMirror::getRegistryEntries() const
{
    // NETCOM_STUB
    return {};
}

MirrorStatistics RegistryMirror::getMirrorStatistics() const
{
    // NETCOM_STUB
    return {};
}

std::string RegistryMirror::getLastRetryReportText() const
{
    // NETCOM_STUB
    return {};
}

void RegistryMirror::onReceivedPublication([[maybe_unused]] const std::string &topic,
                                           [[maybe_unused]] const Envelope::Envelope &envelope)
{
    // NETCOM_STUB
}

void RegistryMirror::onReceivedGap([[maybe_unused]] const std::string &topic,
                                   [[maybe_unused]] const uint64_t firstMissing,
                                   [[maybe_unused]] const uint64_t lastMissing)
{
    // NETCOM_STUB
}

void RegistryMirror::onReceivedResponse([[maybe_unused]] const uint64_t requestId,
                                        [[maybe_unused]] const uint16_t messageType,
                                        [[maybe_unused]] const std::vector<uint8_t> &body)
{
    // NETCOM_STUB
}

void RegistryMirror::onReceivedRetryReport(
    [[maybe_unused]] const RetryReport::RetryReport &retryReport)
{
    // NETCOM_STUB
}

bool RegistryMirror::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void RegistryMirror::closeSockets()
{
    // NETCOM_STUB
}

void RegistryMirror::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                       [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void RegistryMirror::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void RegistryMirror::startResynchronisation(
    [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void RegistryMirror::applyRegistryEntry(
    [[maybe_unused]] const FleetMessages::RegistryEntry &registryEntry)
{
    // NETCOM_STUB
}

} // namespace netcom::RegistryMirror
