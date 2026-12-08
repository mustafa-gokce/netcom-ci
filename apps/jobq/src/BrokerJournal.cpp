#include "../include/BrokerJournal.h"

namespace netcom::BrokerJournal {

uint16_t fromJournalRecordType([[maybe_unused]] const JournalRecordType journalRecordType)
{
    // NETCOM_STUB
    return 0;
}

JournalRecordType toJournalRecordType([[maybe_unused]] const uint16_t journalRecordType)
{
    // NETCOM_STUB
    return JournalRecordType::UNKNOWN;
}

BrokerJournal::BrokerJournal(const Clock::Clock &clock,
                             const std::string &path,
                             const bool flushEveryRecord)
    : clock(clock)
    , path(path)
    , flushEveryRecord(flushEveryRecord)
    , messageJournal(path, flushEveryRecord)
    , unflushedCount(0)
    , firstUnflushedTime(std::chrono::milliseconds::zero())
    , recordCount(0)
{
    // NETCOM_STUB
}

bool BrokerJournal::open([[maybe_unused]] JournalReplay &journalReplay)
{
    // NETCOM_STUB
    return false;
}

bool BrokerJournal::appendAccepted([[maybe_unused]] const std::string &clientName,
                                   [[maybe_unused]] const std::vector<uint8_t> &submitBytes)
{
    // NETCOM_STUB
    return false;
}

bool BrokerJournal::appendDispatched([[maybe_unused]] const JobTable::JobKey &jobKey,
                                     [[maybe_unused]] const uint32_t attempt,
                                     [[maybe_unused]] const std::string_view workerName)
{
    // NETCOM_STUB
    return false;
}

bool BrokerJournal::appendRequeued([[maybe_unused]] const JobTable::JobKey &jobKey,
                                   [[maybe_unused]] const uint32_t attempt)
{
    // NETCOM_STUB
    return false;
}

bool BrokerJournal::appendFinished(
    [[maybe_unused]] const JobTable::JobKey &jobKey,
    [[maybe_unused]] const JobqDefinitions::JobqStatusType jobqStatusType)
{
    // NETCOM_STUB
    return false;
}

bool BrokerJournal::flush()
{
    // NETCOM_STUB
    return false;
}

bool BrokerJournal::getFlushDue([[maybe_unused]] const std::chrono::milliseconds currentTime) const
{
    // NETCOM_STUB
    return false;
}

bool BrokerJournal::compact([[maybe_unused]] const std::vector<JobTable::Job> &unfinishedJobs)
{
    // NETCOM_STUB
    return false;
}

void BrokerJournal::close()
{
    // NETCOM_STUB
}

bool BrokerJournal::getOpened() const
{
    // NETCOM_STUB
    return false;
}

bool BrokerJournal::getFlushEveryRecord() const
{
    // NETCOM_STUB
    return false;
}

size_t BrokerJournal::getUnflushedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t BrokerJournal::getRecordCount() const
{
    // NETCOM_STUB
    return 0;
}

std::string BrokerJournal::getPath() const
{
    // NETCOM_STUB
    return std::string();
}

std::string BrokerJournal::getCompactionPath() const
{
    // NETCOM_STUB
    return std::string();
}

bool BrokerJournal::appendRecord([[maybe_unused]] const JournalRecordType journalRecordType,
                                 [[maybe_unused]] const std::vector<uint8_t> &payload)
{
    // NETCOM_STUB
    return false;
}

bool BrokerJournal::replayFile([[maybe_unused]] const std::string &filePath,
                               [[maybe_unused]] JournalReplay &journalReplay) const
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::BrokerJournal
