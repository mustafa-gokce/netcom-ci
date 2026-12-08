#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/FleetMessages.h"
#include "../apps/fleet/include/RolloutServer.h"
#include "../patterns/include/RequestClient.h"
#include "../patterns/include/Subscriber.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestRolloutServer
{
public:
    /*
     * Rollout server test fixture: a server on inproc endpoints and request clients that play the devices.
     */
    TestRolloutServer()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , rolloutEndpoint(TestSupport::getUniqueInprocEndpoint("rolloutserver-rollout"))
        , announceEndpoint(TestSupport::getUniqueInprocEndpoint("rolloutserver-announce"))
        , rolloutConfiguration()
        , image()
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestRolloutServer()
    {
        // close the context after every socket of the test
        this->context.reset(nullptr);
    }

    /*
     * Create a rollout server of the configuration and the image of the test.
     */
    [[nodiscard]] std::unique_ptr<RolloutServer::RolloutServer> createRolloutServer()
    {
        // expose the object under test to its owner
        return std::unique_ptr<RolloutServer::RolloutServer>(
            new RolloutServer::RolloutServer(*this->context,
                                             this->mockClock,
                                             WorkerName,
                                             this->rolloutConfiguration,
                                             this->image));
    }

    // delete copy and move operators
    TestRolloutServer(const TestRolloutServer &other) = delete;
    TestRolloutServer &operator=(const TestRolloutServer &other) = delete;
    TestRolloutServer(TestRolloutServer &&other) noexcept = delete;
    TestRolloutServer &operator=(TestRolloutServer &&other) noexcept = delete;

protected:
    static constexpr std::string_view WorkerName = "rollout";      // name of the worker under test
    static constexpr std::chrono::milliseconds StartTime = 1000ms; // steady time of the start
    static constexpr std::chrono::milliseconds StartWallTime
        = 1700000000000ms; // wall time of the start

protected:
    MockClock::MockClock mockClock; // clock that the test moves, read by the worker thread
    std::unique_ptr<Context::Context> context; // context of the test
    const std::string rolloutEndpoint;         // inproc endpoint of the rollout socket
    const std::string announceEndpoint;        // inproc endpoint of the announce socket
    RolloutServer::RolloutConfiguration rolloutConfiguration; // choices of the rollout
    std::vector<uint8_t> image;                               // image of the rollout
};

TEST_CASE_METHOD(TestRolloutServer,
                 "An IDLE device of an open wave gets the manifest, one of a closed wave does not",
                 "[RolloutServer][.][testManifestByStatus]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutServer,
                 "The manifest of the open wave is announced on the live path",
                 "[RolloutServer][.][testAnnouncement]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutServer,
                 "Chunks inside the credit window are served, one beyond it is refused",
                 "[RolloutServer][.][testCredit]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutServer,
                 "Transfers beyond the concurrency bound get BUSY until a slot frees",
                 "[RolloutServer][.][testConcurrencyBound]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutServer,
                 "A slot silent for the idle timeout is freed",
                 "[RolloutServer][.][testIdleSlot]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutServer,
                 "A request below the highest chunk served counts the device as resumed",
                 "[RolloutServer][.][testResumeCounted]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutServer,
                 "Waves open in the order of the plan when the one before ends",
                 "[RolloutServer][.][testWaves]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutServer,
                 "A wave past the halt percent halts the rollout, the next waves never open",
                 "[RolloutServer][.][testHalt]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutServer,
                 "Silent devices of a wave count as failed at the wave timeout",
                 "[RolloutServer][.][testWaveTimeout]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutServer,
                 "The wave reports count updated, resumed and failed devices, bytes and time",
                 "[RolloutServer][.][testWaveReports]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
