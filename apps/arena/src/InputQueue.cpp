#include "../include/InputQueue.h"

namespace netcom::InputQueue {

InputQueue::InputQueue(const size_t capacity,
                       const uint32_t maximumLeadTicks,
                       const uint32_t maximumLagTicks)
    : capacity(capacity)
    , maximumLeadTicks(maximumLeadTicks)
    , maximumLagTicks(maximumLagTicks)
    , queuedInputs()
    , acceptedSequence(0)
    , appliedSequence(0)
    , refusedCount(0)
    , movedCount(0)
{
    // NETCOM_STUB
}

ArenaDefinitions::InputVerdictType InputQueue::push([[maybe_unused]] const uint64_t currentTick,
                                                    [[maybe_unused]] const QueuedInput &queuedInput)
{
    // NETCOM_STUB
    return ArenaDefinitions::InputVerdictType::UNKNOWN;
}

bool InputQueue::pop([[maybe_unused]] const uint64_t tick, [[maybe_unused]] QueuedInput &queuedInput)
{
    // NETCOM_STUB
    return false;
}

void InputQueue::clear()
{
    // NETCOM_STUB
}

uint64_t InputQueue::getAcceptedSequence() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t InputQueue::getAppliedSequence() const
{
    // NETCOM_STUB
    return 0;
}

size_t InputQueue::getSize() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t InputQueue::getRefusedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t InputQueue::getMovedCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::InputQueue
