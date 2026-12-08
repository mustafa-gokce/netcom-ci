#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/AlertRules.h"
#include "../apps/fleet/include/FleetDefinitions.h"
#include "../apps/fleet/include/FleetSettings.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestAlertRules
{
public:
    /*
     * Alert rules test fixture, the rules are pure.
     */
    TestAlertRules()
        : alertRules()
    {}
    ~TestAlertRules() = default;

    // delete copy and move operators
    TestAlertRules(const TestAlertRules &other) = delete;
    TestAlertRules &operator=(const TestAlertRules &other) = delete;
    TestAlertRules(TestAlertRules &&other) noexcept = delete;
    TestAlertRules &operator=(TestAlertRules &&other) noexcept = delete;

protected:
    AlertRules::AlertRules alertRules; // rules under test
};

TEST_CASE_METHOD(TestAlertRules,
                 "The rules file of apps/fleet parses and every kind of line is read",
                 "[AlertRules][.][testParse]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlertRules,
                 "A malformed line refuses the whole file with its line number",
                 "[AlertRules][.][testParseErrors]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlertRules,
                 "A threshold goes NORMAL, WARNING, ALARM and back with hysteresis",
                 "[AlertRules][.][testThreshold]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlertRules,
                 "A change larger than the rate within the window raises ALARM",
                 "[AlertRules][.][testRateOfChange]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlertRules,
                 "A silent device goes OFFLINE and its next sample brings it back",
                 "[AlertRules][.][testSilence]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlertRules,
                 "Samples of unknown kinds or outside every rule are counted and skipped",
                 "[AlertRules][.][testSkipped]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlertRules,
                 "The text of an event names the subject, the rule, the states and the value",
                 "[AlertRules][.][testEventText]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
