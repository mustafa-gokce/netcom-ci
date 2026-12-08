#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/DeviceFleet.h"
#include "../apps/fleet/include/FleetMessages.h"
#include "../apps/fleet/include/FleetSettings.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestDeviceFleet
{
public:
    /*
     * Device fleet test fixture: a fleet on inproc endpoints with the paths of the configuration.
     */
    TestDeviceFleet()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , liveEndpoint(TestSupport::getUniqueInprocEndpoint("devicefleet-live"))
        , durableEndpoint(TestSupport::getUniqueInprocEndpoint("devicefleet-durable"))
        , presenceEndpoint(TestSupport::getUniqueInprocEndpoint("devicefleet-presence"))
        , commandEndpoint(TestSupport::getUniqueInprocEndpoint("devicefleet-command"))
        , deviceFleetConfiguration()
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestDeviceFleet()
    {
        // close the context after every socket of the test
        this->context.reset(nullptr);
    }

    /*
     * Create a fleet of the configuration of the test.
     */
    [[nodiscard]] std::unique_ptr<DeviceFleet::DeviceFleet> createDeviceFleet()
    {
        // expose the object under test to its owner
        return std::unique_ptr<DeviceFleet::DeviceFleet>(
            new DeviceFleet::DeviceFleet(*this->context,
                                         this->mockClock,
                                         WorkerName,
                                         this->deviceFleetConfiguration));
    }

    // delete copy and move operators
    TestDeviceFleet(const TestDeviceFleet &other) = delete;
    TestDeviceFleet &operator=(const TestDeviceFleet &other) = delete;
    TestDeviceFleet(TestDeviceFleet &&other) noexcept = delete;
    TestDeviceFleet &operator=(TestDeviceFleet &&other) noexcept = delete;

protected:
    static constexpr std::string_view WorkerName = "fleet";        // name of the worker under test
    static constexpr std::chrono::milliseconds StartTime = 1000ms; // steady time of the start
    static constexpr std::chrono::milliseconds StartWallTime
        = 1700000000000ms; // wall time of the start

protected:
    MockClock::MockClock mockClock; // clock that the test moves, read by the worker thread
    std::unique_ptr<Context::Context> context; // context of the test
    const std::string liveEndpoint;            // inproc endpoint of the live socket
    const std::string durableEndpoint;         // inproc endpoint of the durable socket
    const std::string presenceEndpoint;        // inproc endpoint of the presence socket
    const std::string commandEndpoint;         // inproc endpoint of the command socket
    DeviceFleet::DeviceFleetConfiguration deviceFleetConfiguration; // configuration of the fleet
};

TEST_CASE_METHOD(TestDeviceFleet,
                 "The same seed gives the same samples and the same device names on every run",
                 "[DeviceFleet][.][testSeededStream]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "Samples are stamped with the wall clock, never with the steady time",
                 "[DeviceFleet][.][testWallClockStamp]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "A device publishes every sensor at its rate with a sequence per topic",
                 "[DeviceFleet][.][testLiveSamples]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "A burst raises the rate of a device, a dropout silences it, both end on time",
                 "[DeviceFleet][.][testBurstsAndDropouts]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "Durable batches carry their period in the layout with a growing sequence",
                 "[DeviceFleet][.][testDurableBatches]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "A refused durable batch is retried with backoff and ends with a retry report",
                 "[DeviceFleet][.][testDurableRetry]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "Devices are spread over the proxy nodes by the shard of their prefix",
                 "[DeviceFleet][.][testShards]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "Presence updates renew every device in time and say OFFLINE on stop",
                 "[DeviceFleet][.][testPresence]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "A rate command changes the rate of one device and is acknowledged",
                 "[DeviceFleet][.][testRateCommand]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "A command for an unknown device is answered as not accepted",
                 "[DeviceFleet][.][testUnknownDeviceCommand]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "A manifest starts downloads and activated devices report the new version",
                 "[DeviceFleet][.][testRollout]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "A dropout during a download resumes from the first unconfirmed chunk",
                 "[DeviceFleet][.][testRolloutResume]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceFleet,
                 "Secured mode opens one socket and key per device up to its maximum",
                 "[DeviceFleet][.][testSecuredMode]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
