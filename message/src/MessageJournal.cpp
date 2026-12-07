#include "../include/MessageJournal.h"

namespace netcom::MessageJournal {

std::vector<uint8_t> getJournalRecordBytes([[maybe_unused]] const JournalRecord &journalRecord)
{
    // NETCOM_STUB
    return std::vector<uint8_t>();
}

bool readJournalRecords([[maybe_unused]] const std::string &path,
                        [[maybe_unused]] std::vector<JournalRecord> &journalRecords,
                        [[maybe_unused]] size_t &skippedByteCount)
{
    // NETCOM_STUB
    return false;
}

MessageJournal::MessageJournal(const std::string &path, const bool flushEveryRecord)
    : path(path)
    , flushEveryRecord(flushEveryRecord)
    , stream()
    , nextSequence(1)
{
    // NETCOM_STUB
}

MessageJournal::~MessageJournal()
{
    // NETCOM_STUB
}

bool MessageJournal::open()
{
    // NETCOM_STUB
    return false;
}

bool MessageJournal::append([[maybe_unused]] const uint16_t recordType,
                            [[maybe_unused]] const std::chrono::milliseconds wallTime,
                            [[maybe_unused]] const std::vector<uint8_t> &payload)
{
    // NETCOM_STUB
    return false;
}

bool MessageJournal::flush()
{
    // NETCOM_STUB
    return false;
}

void MessageJournal::close()
{
    // NETCOM_STUB
}

bool MessageJournal::getOpened() const
{
    // NETCOM_STUB
    return false;
}

std::string MessageJournal::getPath() const
{
    // NETCOM_STUB
    return std::string();
}

uint64_t MessageJournal::getNextSequence() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::MessageJournal
