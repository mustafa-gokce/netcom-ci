#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/LegacyFrameDecoder.h"
#include "../apps/fleet/include/LegacyGateway.h"
#include "../patterns/include/Subscriber.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"
#include "../transport/include/Socket.h"
#include "../transport/include/SocketOptions.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestLegacyGateway
{
public:
    /*
     * Legacy gateway test fixture: a second STREAM socket plays the device, a subscriber and a PULL take the paths.
     */
    TestLegacyGateway()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , liveEndpoint(TestSupport::getUniqueInprocEndpoint("legacygateway-live"))
        , durableEndpoint(TestSupport::getUniqueInprocEndpoint("legacygateway-durable"))
        , legacyEndpoint(TestSupport::getWildcardEndpoint())
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestLegacyGateway()
    {
        // close the context after every socket of the test
        this->context.reset(nullptr);
    }

    /*
     * Create a gateway on the endpoints of the test.
     */
    [[nodiscard]] std::unique_ptr<LegacyGateway::LegacyGateway> createLegacyGateway()
    {
        // expose the object under test to its owner
        return std::unique_ptr<LegacyGateway::LegacyGateway>(
            new LegacyGateway::LegacyGateway(*this->context,
                                             this->mockClock,
                                             WorkerName,
                                             this->legacyEndpoint,
                                             this->liveEndpoint,
                                             this->durableEndpoint,
                                             SocketOptions::SocketOptions()));
    }

    // delete copy and move operators
    TestLegacyGateway(const TestLegacyGateway &other) = delete;
    TestLegacyGateway &operator=(const TestLegacyGateway &other) = delete;
    TestLegacyGateway(TestLegacyGateway &&other) noexcept = delete;
    TestLegacyGateway &operator=(TestLegacyGateway &&other) noexcept = delete;

protected:
    static constexpr std::string_view WorkerName = "gateway";      // name of the worker under test
    static constexpr std::chrono::milliseconds StartTime = 1000ms; // steady time of the start
    static constexpr std::chrono::milliseconds StartWallTime
        = 1700000000000ms; // wall time of the start

protected:
    MockClock::MockClock mockClock; // clock that the test moves, read by the worker thread
    std::unique_ptr<Context::Context> context; // context of the test
    const std::string liveEndpoint;            // inproc endpoint of the live socket
    const std::string durableEndpoint;         // inproc endpoint of the durable socket
    const std::string legacyEndpoint; // TCP endpoint of the STREAM socket, STREAM speaks TCP only
};

TEST_CASE_METHOD(TestLegacyGateway,
                 "Frames of a legacy device become live samples and durable batches",
                 "[LegacyGateway][.][testTranslate]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyGateway,
                 "A frame split over two TCP reads is reassembled",
                 "[LegacyGateway][.][testSplitFrame]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyGateway,
                 "Garbage and CRC errors are counted and the next good frame still passes",
                 "[LegacyGateway][.][testGarbage]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyGateway,
                 "A connection may only send the device of its first sample",
                 "[LegacyGateway][.][testDeviceBinding]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyGateway,
                 "A connection that passes its frame rate is closed and counted",
                 "[LegacyGateway][.][testRateLimit]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyGateway,
                 "A connection beyond the maximum connection count is closed at once",
                 "[LegacyGateway][.][testConnectionLimit]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyGateway,
                 "An idle connection is closed after the idle timeout",
                 "[LegacyGateway][.][testIdleTimeout]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyGateway,
                 "Legacy samples carry CLOCK_UNSYNCED and the time of the gateway",
                 "[LegacyGateway][.][testClockFlag]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
