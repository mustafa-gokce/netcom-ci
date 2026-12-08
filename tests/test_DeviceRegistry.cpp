#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/DeviceRegistry.h"
#include "../apps/fleet/include/FleetMessages.h"
#include "../patterns/include/RequestClient.h"
#include "../patterns/include/Subscriber.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"
#include "../transport/include/Socket.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestDeviceRegistry
{
public:
    /*
     * Device registry test fixture: a registry on inproc endpoints, a presence PUSH, an update subscriber and a snapshot client.
     */
    TestDeviceRegistry()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , snapshotEndpoint(TestSupport::getUniqueInprocEndpoint("deviceregistry-snapshot"))
        , updateEndpoint(TestSupport::getUniqueInprocEndpoint("deviceregistry-update"))
        , presenceEndpoint(TestSupport::getUniqueInprocEndpoint("deviceregistry-presence"))
        , deviceRegistryConfiguration()
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestDeviceRegistry()
    {
        // close the context after every socket of the test
        this->context.reset(nullptr);
    }

    /*
     * Create a registry of the configuration of the test.
     */
    [[nodiscard]] std::unique_ptr<DeviceRegistry::DeviceRegistry> createDeviceRegistry()
    {
        // expose the object under test to its owner
        return std::unique_ptr<DeviceRegistry::DeviceRegistry>(
            new DeviceRegistry::DeviceRegistry(*this->context,
                                               this->mockClock,
                                               WorkerName,
                                               this->deviceRegistryConfiguration));
    }

    // delete copy and move operators
    TestDeviceRegistry(const TestDeviceRegistry &other) = delete;
    TestDeviceRegistry &operator=(const TestDeviceRegistry &other) = delete;
    TestDeviceRegistry(TestDeviceRegistry &&other) noexcept = delete;
    TestDeviceRegistry &operator=(TestDeviceRegistry &&other) noexcept = delete;

protected:
    static constexpr std::string_view WorkerName = "registry";     // name of the worker under test
    static constexpr std::chrono::milliseconds StartTime = 1000ms; // steady time of the start
    static constexpr std::chrono::milliseconds StartWallTime
        = 1700000000000ms; // wall time of the start

protected:
    MockClock::MockClock mockClock; // clock that the test moves, read by the worker thread
    std::unique_ptr<Context::Context> context; // context of the test
    const std::string snapshotEndpoint;        // inproc endpoint of the snapshot socket
    const std::string updateEndpoint;          // inproc endpoint of the update socket
    const std::string presenceEndpoint;        // inproc endpoint of the presence socket
    DeviceRegistry::DeviceRegistryConfiguration
        deviceRegistryConfiguration; // configuration of the registry
};

TEST_CASE_METHOD(TestDeviceRegistry,
                 "A presence update creates an entry with the next sequence and publishes it",
                 "[DeviceRegistry][.][testCreate]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceRegistry,
                 "A renewal keeps the entry and publishes the new last seen time",
                 "[DeviceRegistry][.][testRenew]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceRegistry,
                 "An entry not renewed in its time to live expires and is published as EXPIRED",
                 "[DeviceRegistry][.][testExpiry]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceRegistry,
                 "OFFLINE removes the entry at once",
                 "[DeviceRegistry][.][testOffline]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceRegistry,
                 "Snapshot pages follow the device names, carry the sequence and end with complete",
                 "[DeviceRegistry][.][testSnapshotPages]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceRegistry,
                 "A subscriber of a site prefix gets the updates of that site only",
                 "[DeviceRegistry][.][testSubtree]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceRegistry,
                 "A heartbeat with the sequence and the entry count goes out while nothing changes",
                 "[DeviceRegistry][.][testHeartbeat]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceRegistry,
                 "A new device at the maximum entry count is refused and counted",
                 "[DeviceRegistry][.][testMaximumEntries]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDeviceRegistry,
                 "A malformed presence update is counted and changes nothing",
                 "[DeviceRegistry][.][testMalformedPresence]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
