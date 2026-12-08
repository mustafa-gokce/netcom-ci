#include "../include/ReplayRecorder.h"

namespace netcom::ReplayRecorder {

std::string getReplayFileName([[maybe_unused]] const uint32_t roomId,
                              [[maybe_unused]] const uint64_t seed)
{
    // NETCOM_STUB
    return std::string();
}

ReplayRecorder::ReplayRecorder(const std::string &path)
    : path(path)
    , journal(nullptr)
    , recordCount(0)
{
    // NETCOM_STUB
}

ReplayRecorder::~ReplayRecorder()
{
    // NETCOM_STUB
}

bool ReplayRecorder::open([[maybe_unused]] const uint32_t roomId,
                          [[maybe_unused]] const uint64_t seed,
                          [[maybe_unused]] const std::chrono::milliseconds tickPeriod,
                          [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return false;
}

bool ReplayRecorder::addPlayerJoined([[maybe_unused]] const uint64_t tick,
                                     [[maybe_unused]] const uint16_t entityId,
                                     [[maybe_unused]] const std::string &name,
                                     [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return false;
}

bool ReplayRecorder::addPlayerLeft([[maybe_unused]] const uint64_t tick,
                                   [[maybe_unused]] const uint16_t entityId,
                                   [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return false;
}

bool ReplayRecorder::addTickInputs(
    [[maybe_unused]] const uint64_t tick,
    [[maybe_unused]] const std::vector<World::PlayerInput> &playerInputs,
    [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return false;
}

bool ReplayRecorder::addChecksum([[maybe_unused]] const uint64_t tick,
                                 [[maybe_unused]] const uint32_t checksum,
                                 [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return false;
}

bool ReplayRecorder::close([[maybe_unused]] const uint64_t tick,
                           [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return false;
}

bool ReplayRecorder::getOpened() const
{
    // NETCOM_STUB
    return false;
}

std::string ReplayRecorder::getPath() const
{
    // NETCOM_STUB
    return std::string();
}

uint64_t ReplayRecorder::getRecordCount() const
{
    // NETCOM_STUB
    return 0;
}

bool ReplayRecorder::append(
    [[maybe_unused]] const ArenaDefinitions::ReplayRecordType replayRecordType,
    [[maybe_unused]] const std::chrono::milliseconds wallTime,
    [[maybe_unused]] const std::vector<uint8_t> &payload)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::ReplayRecorder
