#include "../include/ReplayPlayer.h"

#include "../include/ArenaSettings.h"

namespace netcom::ReplayPlayer {

std::string getReplayResultText([[maybe_unused]] const ReplayResult &replayResult)
{
    // NETCOM_STUB
    return std::string();
}

ReplayPlayer::ReplayPlayer()
    : journalRecords()
    , recordIndex(0)
    , world(0)
    , tickPeriod(ArenaSettings::TICK_PERIOD_MSEC)
    , replayResult()
{
    // NETCOM_STUB
}

ReplayPlayer::~ReplayPlayer()
{
    // NETCOM_STUB
}

bool ReplayPlayer::load([[maybe_unused]] const std::string &path)
{
    // NETCOM_STUB
    return false;
}

bool ReplayPlayer::stepTick()
{
    // NETCOM_STUB
    return false;
}

bool ReplayPlayer::play([[maybe_unused]] ReplayResult &replayResult)
{
    // NETCOM_STUB
    return false;
}

const World::World &ReplayPlayer::getWorld() const
{
    // NETCOM_STUB
    return this->world;
}

ReplayResult ReplayPlayer::getReplayResult() const
{
    // NETCOM_STUB
    return ReplayResult();
}

std::chrono::milliseconds ReplayPlayer::getTickPeriod() const
{
    // NETCOM_STUB
    return std::chrono::milliseconds::zero();
}

bool ReplayPlayer::getEnded() const
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::ReplayPlayer
