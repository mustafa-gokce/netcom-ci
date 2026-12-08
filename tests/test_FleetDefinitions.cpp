#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/FleetDefinitions.h"
#include "../apps/fleet/include/FleetSettings.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestFleetDefinitions
{
public:
    /*
     * Fleet definitions test fixture, the functions are pure.
     */
    TestFleetDefinitions()
        : allowedPrefixes({"site1.", "site2.dev0001."})
    {}
    ~TestFleetDefinitions() = default;

    // delete copy and move operators
    TestFleetDefinitions(const TestFleetDefinitions &other) = delete;
    TestFleetDefinitions &operator=(const TestFleetDefinitions &other) = delete;
    TestFleetDefinitions(TestFleetDefinitions &&other) noexcept = delete;
    TestFleetDefinitions &operator=(TestFleetDefinitions &&other) noexcept = delete;

protected:
    std::vector<std::string> allowedPrefixes; // prefixes of the prefix checks
};

TEST_CASE_METHOD(TestFleetDefinitions,
                 "Every enum converts to its integer or text and back, an unknown one to UNKNOWN",
                 "[FleetDefinitions][.][testConverters]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetDefinitions,
                 "The fleet message types lie in their range and no library type does",
                 "[FleetDefinitions][.][testMessageTypeRange]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetDefinitions,
                 "Device names have a site, the separator and four digits, and nothing else is one",
                 "[FleetDefinitions][.][testDeviceNames]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetDefinitions,
                 "A topic reads back into site, device and sensor, a malformed topic is refused",
                 "[FleetDefinitions][.][testReadTopic]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetDefinitions,
                 "Topic prefixes of one, two and three levels end with the separator",
                 "[FleetDefinitions][.][testTopicPrefix]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetDefinitions,
                 "Every sensor kind has a name, unit, number type and range, its name finds it",
                 "[FleetDefinitions][.][testSensorProperties]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetDefinitions,
                 "Key names replace the separator and give the device name back",
                 "[FleetDefinitions][.][testKeyNames]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetDefinitions,
                 "A prefix check is byte by byte, only the empty prefix allows the empty one",
                 "[FleetDefinitions][.][testPrefixAllowed]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetDefinitions,
                 "The batch, snapshot and chunk limits follow the message limits of Settings",
                 "[FleetDefinitions][.][testLimits]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
