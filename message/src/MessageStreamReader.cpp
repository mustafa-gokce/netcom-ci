#include "../include/MessageStreamReader.h"

namespace netcom::MessageStreamReader {

MessageStreamReader::MessageStreamReader()
    : MessageStreamReader(MessageInspector::MessageLimits())
{
    // NETCOM_STUB
}

MessageStreamReader::MessageStreamReader(const MessageInspector::MessageLimits &messageLimits)
    : messageLimits(messageLimits)
    , buffer()
    , skippedByteCount(0)
    , recordCount(0)
{
    // NETCOM_STUB
}

MessageStreamReader::~MessageStreamReader()
{
    // NETCOM_STUB
}

void MessageStreamReader::feed([[maybe_unused]] const uint8_t *data,
                               [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
}

Definitions::MessageStatusType MessageStreamReader::next(
    [[maybe_unused]] MessageJournal::JournalRecord &journalRecord)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

void MessageStreamReader::clear()
{
    // NETCOM_STUB
}

size_t MessageStreamReader::getSkippedByteCount() const
{
    // NETCOM_STUB
    return 0;
}

size_t MessageStreamReader::getBufferedSize() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t MessageStreamReader::getRecordCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::MessageStreamReader
