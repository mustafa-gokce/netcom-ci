#include "../include/AlertRules.h"

namespace netcom::AlertRules {

std::string getAlertEventText([[maybe_unused]] const AlertEvent &alertEvent)
{
    // NETCOM_STUB
    return {};
}

AlertRules::AlertRules()
    : alertRules()
    , alertStateTypes()
    , rateWindows()
    , silenceTrackers()
    , skippedCount(0)
{
    // NETCOM_STUB
}

bool AlertRules::parse([[maybe_unused]] const std::string &rulesText,
                       [[maybe_unused]] std::string &errorText)
{
    // NETCOM_STUB
    return false;
}

bool AlertRules::load([[maybe_unused]] const std::string &path,
                      [[maybe_unused]] std::string &errorText)
{
    // NETCOM_STUB
    return false;
}

std::vector<AlertEvent> AlertRules::onSample(
    [[maybe_unused]] const std::string &topic,
    [[maybe_unused]] const FleetMessages::SampleValue &sampleValue,
    [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return {};
}

std::vector<AlertEvent> AlertRules::maintain(
    [[maybe_unused]] const std::chrono::milliseconds currentTime,
    [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return {};
}

FleetDefinitions::AlertStateType AlertRules::getAlertStateType(
    [[maybe_unused]] const std::string &subject, [[maybe_unused]] const size_t ruleIndex) const
{
    // NETCOM_STUB
    return FleetDefinitions::AlertStateType::UNKNOWN;
}

const std::vector<AlertRule> &AlertRules::getAlertRules() const
{
    // NETCOM_STUB
    return this->alertRules;
}

uint64_t AlertRules::getSkippedCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::AlertRules
