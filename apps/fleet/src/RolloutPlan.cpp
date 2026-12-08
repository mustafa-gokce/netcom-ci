#include "../include/RolloutPlan.h"

namespace netcom::RolloutPlan {

RolloutPlan::RolloutPlan(const uint32_t haltPercent)
    : haltPercent(haltPercent)
    , rolloutWaves()
{
    // NETCOM_STUB
}

bool RolloutPlan::parse([[maybe_unused]] const std::string_view planText,
                        [[maybe_unused]] std::string &errorText)
{
    // NETCOM_STUB
    return false;
}

const std::vector<RolloutWave> &RolloutPlan::getRolloutWaves() const
{
    // NETCOM_STUB
    return this->rolloutWaves;
}

bool RolloutPlan::getWaveIndexWithSiteName([[maybe_unused]] const std::string_view siteName,
                                           [[maybe_unused]] size_t &waveIndex) const
{
    // NETCOM_STUB
    return false;
}

bool RolloutPlan::getHalted([[maybe_unused]] const size_t deviceCount,
                            [[maybe_unused]] const size_t failedCount) const
{
    // NETCOM_STUB
    return false;
}

uint32_t RolloutPlan::getHaltPercent() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::RolloutPlan
