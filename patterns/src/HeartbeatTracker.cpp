#include "../include/HeartbeatTracker.h"

#include "../../core/include/Settings.h"

namespace netcom::HeartbeatTracker {

HeartbeatTracker::HeartbeatTracker()
    : HeartbeatTracker(Settings::HEARTBEAT_TIMEOUT_MSEC)
{
    // NETCOM_STUB
}

HeartbeatTracker::HeartbeatTracker(const std::chrono::milliseconds heartbeatTimeout)
    : heartbeatTimeout(heartbeatTimeout)
    , lastSeenTimes()
{
    // NETCOM_STUB
}

HeartbeatTracker::~HeartbeatTracker()
{
    // NETCOM_STUB
}

void HeartbeatTracker::setSeen([[maybe_unused]] const std::string &peerName,
                               [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void HeartbeatTracker::removePeer([[maybe_unused]] const std::string &peerName)
{
    // NETCOM_STUB
}

std::vector<std::string> HeartbeatTracker::getExpiredPeers(
    [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return std::vector<std::string>();
}

bool HeartbeatTracker::getAlive([[maybe_unused]] const std::string &peerName,
                                [[maybe_unused]] const std::chrono::milliseconds currentTime) const
{
    // NETCOM_STUB
    return false;
}

size_t HeartbeatTracker::getPeerCount() const
{
    // NETCOM_STUB
    return 0;
}

std::chrono::milliseconds HeartbeatTracker::getHeartbeatTimeout() const
{
    // NETCOM_STUB
    return std::chrono::milliseconds::zero();
}

} // namespace netcom::HeartbeatTracker
