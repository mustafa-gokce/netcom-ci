#include "../include/WorkerSelector.h"

namespace netcom::WorkerSelector {

std::string_view fromSelectionStrategyType(
    [[maybe_unused]] const SelectionStrategyType selectionStrategyType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

SelectionStrategyType toSelectionStrategyType(
    [[maybe_unused]] const std::string_view selectionStrategyType)
{
    // NETCOM_STUB
    return SelectionStrategyType::UNKNOWN;
}

WorkerSelector::WorkerSelector(const SelectionStrategyType selectionStrategyType,
                               const uint32_t seed)
    : selectionStrategyType(selectionStrategyType)
    , randomGenerator(seed)
    , workerLoads()
    , readyQueue()
    , nextWorkerIndex(0)
{
    // NETCOM_STUB
}

WorkerSelector::~WorkerSelector()
{
    // NETCOM_STUB
}

size_t WorkerSelector::addWorker()
{
    // NETCOM_STUB
    return 0;
}

void WorkerSelector::removeWorker([[maybe_unused]] const size_t workerIndex)
{
    // NETCOM_STUB
}

void WorkerSelector::addCredit([[maybe_unused]] const size_t workerIndex,
                               [[maybe_unused]] const uint32_t credit)
{
    // NETCOM_STUB
}

bool WorkerSelector::select([[maybe_unused]] const uint64_t key,
                            [[maybe_unused]] size_t &workerIndex)
{
    // NETCOM_STUB
    return false;
}

void WorkerSelector::setCompleted([[maybe_unused]] const size_t workerIndex)
{
    // NETCOM_STUB
}

SelectionStrategyType WorkerSelector::getSelectionStrategyType() const
{
    // NETCOM_STUB
    return SelectionStrategyType::UNKNOWN;
}

WorkerLoad WorkerSelector::getWorkerLoad([[maybe_unused]] const size_t workerIndex) const
{
    // NETCOM_STUB
    return WorkerLoad();
}

size_t WorkerSelector::getWorkerCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t WorkerSelector::getCredit() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::WorkerSelector
