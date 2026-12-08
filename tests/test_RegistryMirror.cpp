#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/DeviceRegistry.h"
#include "../apps/fleet/include/RegistryMirror.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"
#include "../transport/include/Socket.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestRegistryMirror
{
public:
    /*
     * Registry mirror test fixture: a registry and a mirror on inproc endpoints.
     */
    TestRegistryMirror()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , snapshotEndpoint(TestSupport::getUniqueInprocEndpoint("registrymirror-snapshot"))
        , updateEndpoint(TestSupport::getUniqueInprocEndpoint("registrymirror-update"))
        , presenceEndpoint(TestSupport::getUniqueInprocEndpoint("registrymirror-presence"))
        , prefix()
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestRegistryMirror()
    {
        // close the context after every socket of the test
        this->context.reset(nullptr);
    }

    /*
     * Create a mirror of the prefix of the test.
     */
    [[nodiscard]] std::unique_ptr<RegistryMirror::RegistryMirror> createRegistryMirror()
    {
        // expose the object under test to its owner
        return std::unique_ptr<RegistryMirror::RegistryMirror>(
            new RegistryMirror::RegistryMirror(*this->context,
                                               this->mockClock,
                                               WorkerName,
                                               this->snapshotEndpoint,
                                               this->updateEndpoint,
                                               this->prefix,
                                               7));
    }

    // delete copy and move operators
    TestRegistryMirror(const TestRegistryMirror &other) = delete;
    TestRegistryMirror &operator=(const TestRegistryMirror &other) = delete;
    TestRegistryMirror(TestRegistryMirror &&other) noexcept = delete;
    TestRegistryMirror &operator=(TestRegistryMirror &&other) noexcept = delete;

protected:
    static constexpr std::string_view WorkerName = "mirror";       // name of the worker under test
    static constexpr std::chrono::milliseconds StartTime = 1000ms; // steady time of the start
    static constexpr std::chrono::milliseconds StartWallTime
        = 1700000000000ms; // wall time of the start

protected:
    MockClock::MockClock mockClock; // clock that the test moves, read by the worker thread
    std::unique_ptr<Context::Context> context; // context of the test
    const std::string snapshotEndpoint;        // inproc endpoint of the snapshot socket
    const std::string updateEndpoint;          // inproc endpoint of the update socket
    const std::string presenceEndpoint;        // inproc endpoint of the presence socket
    std::string prefix;                        // prefix of the replica
};

TEST_CASE_METHOD(TestRegistryMirror,
                 "A late mirror takes the snapshot at N and applies the updates after N",
                 "[RegistryMirror][.][testLateJoin]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRegistryMirror,
                 "Updates during the snapshot are applied after it, a stale one is dropped",
                 "[RegistryMirror][.][testUpdatesDuringSnapshot]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRegistryMirror,
                 "A gap in a device topic starts a resynchronisation to the same replica",
                 "[RegistryMirror][.][testGapResync]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRegistryMirror,
                 "A heartbeat entry count unlike the replica starts a resynchronisation",
                 "[RegistryMirror][.][testSizeMismatch]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRegistryMirror,
                 "A silent registry gives a retry report and the next attempt waits",
                 "[RegistryMirror][.][testRegistryGone]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRegistryMirror,
                 "A mirror of a site prefix holds that site only",
                 "[RegistryMirror][.][testSubtreeReplica]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRegistryMirror,
                 "An entry whose time to live passed without an update is removed by the mirror",
                 "[RegistryMirror][.][testLostRemoval]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
