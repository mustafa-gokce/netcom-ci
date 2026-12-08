#include "../include/BrokerStatistics.h"

namespace netcom::BrokerStatistics {

std::string_view fromCounterType([[maybe_unused]] const CounterType counterType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

CounterType toCounterType([[maybe_unused]] const std::string_view counterType)
{
    // NETCOM_STUB
    return CounterType::UNKNOWN;
}

BrokerStatistics::BrokerStatistics(const std::string_view brokerName, const size_t waitSampleCount)
    : brokerName(brokerName)
    , waitSampleCount(waitSampleCount)
    , counts()
    , waitSamples()
    , lastPublishTime(std::chrono::milliseconds::zero())
    , published(false)
{
    // NETCOM_STUB
}

void BrokerStatistics::addCount([[maybe_unused]] const CounterType counterType,
                                [[maybe_unused]] const uint64_t count)
{
    // NETCOM_STUB
}

void BrokerStatistics::addWaitTime([[maybe_unused]] const std::string &service,
                                   [[maybe_unused]] const std::chrono::milliseconds waitTime)
{
    // NETCOM_STUB
}

bool BrokerStatistics::getPublishDue([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return false;
}

JobqMessages::StatisticsMessage BrokerStatistics::getStatisticsMessage(
    [[maybe_unused]] const JobqDefinitions::PairStateType pairStateType,
    [[maybe_unused]] const bool draining,
    [[maybe_unused]] const std::vector<JobqMessages::ServiceStatistic> &serviceStatistics) const
{
    // NETCOM_STUB
    return JobqMessages::StatisticsMessage(nullptr, 0);
}

uint64_t BrokerStatistics::getCount([[maybe_unused]] const CounterType counterType) const
{
    // NETCOM_STUB
    return 0;
}

std::chrono::milliseconds BrokerStatistics::getWaitPercentile(
    [[maybe_unused]] const std::string &service, [[maybe_unused]] const uint32_t percentile) const
{
    // NETCOM_STUB
    return std::chrono::milliseconds::zero();
}

std::vector<ControlMessages::ControlStatistic> BrokerStatistics::getControlStatistics() const
{
    // NETCOM_STUB
    return std::vector<ControlMessages::ControlStatistic>();
}

std::string BrokerStatistics::getBrokerName() const
{
    // NETCOM_STUB
    return std::string();
}

} // namespace netcom::BrokerStatistics
