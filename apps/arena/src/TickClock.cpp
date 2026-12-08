#include "../include/TickClock.h"

namespace netcom::TickClock {

TickClock::TickClock(const std::chrono::milliseconds tickPeriod, const uint32_t maximumCatchUpTicks)
    : tickPeriod(tickPeriod)
    , maximumCatchUpTicks(maximumCatchUpTicks)
    , started(false)
    , nextTickTime(std::chrono::milliseconds::zero())
    , tick(0)
    , droppedPeriodCount(0)
{
    // NETCOM_STUB
}

void TickClock::start([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

uint32_t TickClock::getDueTicks([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return 0;
}

std::chrono::milliseconds TickClock::getTimeUntilNextTick(
    [[maybe_unused]] const std::chrono::milliseconds currentTime) const
{
    // NETCOM_STUB
    return std::chrono::milliseconds::zero();
}

uint64_t TickClock::getTick() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t TickClock::getDroppedPeriodCount() const
{
    // NETCOM_STUB
    return 0;
}

std::chrono::milliseconds TickClock::getTickPeriod() const
{
    // NETCOM_STUB
    return std::chrono::milliseconds::zero();
}

bool TickClock::getStarted() const
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::TickClock
