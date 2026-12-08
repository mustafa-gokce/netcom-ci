#ifndef NETCOM_ALERT_RULES_H
#define NETCOM_ALERT_RULES_H

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "../../../patterns/include/HeartbeatTracker.h"
#include "../include/FleetDefinitions.h"
#include "../include/FleetMessages.h"

namespace netcom::AlertRules {

/*
 * One line of the rules file.
 */
struct AlertRule
{
    FleetDefinitions::AlertRuleType alertRuleType
        = FleetDefinitions::AlertRuleType::UNKNOWN; // kind of the rule
    std::string prefix;                             // topic prefix that the rule watches
    FleetDefinitions::SensorKindType sensorKindType
        = FleetDefinitions::SensorKindType::UNKNOWN; // sensor of a threshold or rate rule
    bool above = true;          // a threshold rule fires above its limits, below otherwise
    double warningLimit = 0.0;  // warning limit of a threshold rule
    double alarmLimit = 0.0;    // alarm limit of a threshold rule
    double largestChange = 0.0; // largest change within the window of a rate rule
    std::chrono::milliseconds window
        = std::chrono::milliseconds::zero(); // window of a rate rule, silence of a silence rule
    size_t lineNumber = 0;                   // line of the rule in the rules file
};

/*
 * Change of the alert state of a topic or a device.
 */
struct AlertEvent
{
    std::string subject;  // topic of a threshold or rate rule, device name of a silence rule
    size_t ruleIndex = 0; // index of the rule that changed the state
    FleetDefinitions::AlertStateType previousAlertStateType
        = FleetDefinitions::AlertStateType::UNKNOWN; // state before
    FleetDefinitions::AlertStateType alertStateType
        = FleetDefinitions::AlertStateType::UNKNOWN; // state after
    double value = 0.0; // value that changed the state, 0 for a silence
    std::chrono::milliseconds wallTime
        = std::chrono::milliseconds::zero(); // wall time of the sample or of the check
};

/*
 * Get the one line of an alert event for the log of the alerter.
 */
[[nodiscard]] std::string getAlertEventText(const AlertEvent &alertEvent);

class AlertRules final
{
public:
    /*
     * The rules of the alerter, without sockets: thresholds, rates of change and silence.
     * A rules file holds one rule per line, and # starts a comment.
     * A threshold rule is threshold PREFIX SENSOR above|below WARNING ALARM, such as threshold site. temp above 35 45.
     * A rate rule reads rate PREFIX SENSOR CHANGE SECONDS, such as rate site. temp 5 60.
     * A silence rule reads silence PREFIX SECONDS, such as silence site. 10.
     * A threshold leaves WARNING or ALARM only when the value is back inside the warning limit by one percent of it.
     * So a value on the limit does not flap.
     * A silence rule tracks every device of its prefix with a heartbeat tracker and turns it OFFLINE.
     * The next sample of an OFFLINE device turns it back to NORMAL.
     * A sample of an unknown sensor kind or outside every rule is counted and skipped, never an error.
     */
    AlertRules();
    ~AlertRules() = default;

    // delete copy constructor and copy assignment operator
    AlertRules(const AlertRules &) = delete;
    AlertRules &operator=(const AlertRules &) = delete;

    // delete move constructor and move assignment operator
    AlertRules(AlertRules &&) = delete;
    AlertRules &operator=(AlertRules &&) = delete;

public:
    /*
     * Read the rules of a text, all of them or none; get false with the line and the reason in the error text.
     * More rules than the maximum alert rule count are refused.
     */
    [[nodiscard]] bool parse(const std::string &rulesText, std::string &errorText);

    /*
     * Read the rules of a file, all of them or none.
     */
    [[nodiscard]] bool load(const std::string &path, std::string &errorText);

    /*
     * Check a sample of a topic against the rules and get the state changes that it caused.
     */
    [[nodiscard]] std::vector<AlertEvent> onSample(const std::string &topic,
                                                   const FleetMessages::SampleValue &sampleValue,
                                                   std::chrono::milliseconds currentTime);

    /*
     * Check the silence of the devices and get the devices that went OFFLINE.
     */
    [[nodiscard]] std::vector<AlertEvent> maintain(std::chrono::milliseconds currentTime,
                                                   std::chrono::milliseconds wallTime);

    /*
     * Get the alert state of a subject under a rule, NORMAL for one that the rule has not seen.
     */
    [[nodiscard]] FleetDefinitions::AlertStateType getAlertStateType(const std::string &subject,
                                                                     size_t ruleIndex) const;

    /*
     * Get the rules in their order.
     */
    [[nodiscard]] const std::vector<AlertRule> &getAlertRules() const;

    /*
     * Get the number of samples that no rule took.
     */
    [[nodiscard]] uint64_t getSkippedCount() const;

private:
    std::vector<AlertRule> alertRules; // rules in their order
    std::map<std::pair<std::string, size_t>, FleetDefinitions::AlertStateType>
        alertStateTypes; // state of every subject under every rule
    std::map<std::pair<std::string, size_t>, std::deque<std::pair<std::chrono::milliseconds, double>>>
        rateWindows; // values of every topic within the window of every rate rule
    std::map<size_t, std::unique_ptr<HeartbeatTracker::HeartbeatTracker>>
        silenceTrackers;   // tracker of every silence rule
    uint64_t skippedCount; // samples that no rule took
};

} // namespace netcom::AlertRules

#endif // NETCOM_ALERT_RULES_H
