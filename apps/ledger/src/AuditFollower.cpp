#include "../include/AuditFollower.h"

namespace netcom::AuditFollower {

AuditFollower::AuditFollower(Context::Context &context,
                             const Clock::Clock &clock,
                             const AuditFollowerOptions &auditFollowerOptions)
    : GenericWorker::GenericWorker(context, clock, "audit-follower")
    , auditFollowerOptions(auditFollowerOptions)
    , auditStore()
    , auditChains()
    , subscribers()
    , rangeCollectors()
    , rangeClients()
    , waitingRecords()
    , socketShardIndexes()
    , headSequences(auditFollowerOptions.followEndpoints.size())
    , storedCount(0)
    , filledCount(0)
    , brokenCount(0)
{
    // NETCOM_STUB
}

AuditFollower::~AuditFollower()
{
    // the thread uses the members of this class, so it must end before they are destroyed
    this->stop();
}

void AuditFollower::onReceivedPublication([[maybe_unused]] const std::string &topic,
                                          [[maybe_unused]] const Envelope::Envelope &envelope)
{
    // NETCOM_STUB
}

void AuditFollower::onReceivedGap([[maybe_unused]] const std::string &topic,
                                  [[maybe_unused]] const uint64_t firstMissing,
                                  [[maybe_unused]] const uint64_t lastMissing)
{
    // NETCOM_STUB
}

uint64_t AuditFollower::getHeadSequence([[maybe_unused]] const size_t shardIndex) const
{
    // NETCOM_STUB
    return 0;
}

uint64_t AuditFollower::getStoredCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t AuditFollower::getFilledCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t AuditFollower::getBrokenCount() const
{
    // NETCOM_STUB
    return 0;
}

bool AuditFollower::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void AuditFollower::closeSockets()
{
    // NETCOM_STUB
}

void AuditFollower::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                      [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void AuditFollower::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::AuditFollower
