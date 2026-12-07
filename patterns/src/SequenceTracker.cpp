#include "../include/SequenceTracker.h"

namespace netcom::SequenceTracker {

std::string_view fromSequenceStatusType([[maybe_unused]] const SequenceStatusType sequenceStatusType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

SequenceStatusType toSequenceStatusType([[maybe_unused]] const std::string_view sequenceStatusType)
{
    // NETCOM_STUB
    return SequenceStatusType::UNKNOWN;
}

SequenceTracker::SequenceTracker()
    : expectedSequences()
    , gapCount(0)
    , duplicateCount(0)
    , restartCount(0)
{
    // NETCOM_STUB
}

SequenceTracker::~SequenceTracker()
{
    // NETCOM_STUB
}

SequenceStatusType SequenceTracker::track([[maybe_unused]] const std::string &stream,
                                          [[maybe_unused]] const uint64_t sequence,
                                          [[maybe_unused]] SequenceGap &sequenceGap)
{
    // NETCOM_STUB
    return SequenceStatusType::UNKNOWN;
}

void SequenceTracker::clear()
{
    // NETCOM_STUB
}

uint64_t SequenceTracker::getExpectedSequence([[maybe_unused]] const std::string &stream) const
{
    // NETCOM_STUB
    return 0;
}

uint64_t SequenceTracker::getGapCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t SequenceTracker::getDuplicateCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t SequenceTracker::getRestartCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::SequenceTracker
