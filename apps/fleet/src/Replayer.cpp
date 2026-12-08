#include "../include/Replayer.h"

namespace netcom::Replayer {

Replayer::Replayer(const std::string &directory, ReplayHandler::ReplayHandler &replayHandler)
    : replayHandler(replayHandler)
    , recordingIndex(directory)
    , streamReader()
    , stream()
    , fileIndex(0)
    , fileOffset(0)
    , waitingRecord()
    , recordWaiting(false)
    , started(false)
    , startTime(std::chrono::milliseconds::zero())
    , firstWallTime(std::chrono::milliseconds::zero())
    , recordCount(0)
    , skippedByteCount(0)
    , skipCount(0)
{
    // NETCOM_STUB
}

bool Replayer::open()
{
    // NETCOM_STUB
    return false;
}

bool Replayer::replay([[maybe_unused]] const std::chrono::milliseconds currentTime,
                      [[maybe_unused]] const uint32_t speed)
{
    // NETCOM_STUB
    return false;
}

uint64_t Replayer::getRecordCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Replayer::getSkippedByteCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Replayer::getSkipCount() const
{
    // NETCOM_STUB
    return 0;
}

size_t Replayer::getFileCount() const
{
    // NETCOM_STUB
    return 0;
}

bool Replayer::readNextRecord()
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::Replayer
