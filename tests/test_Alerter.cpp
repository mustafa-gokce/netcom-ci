#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/Alerter.h"
#include "../apps/fleet/include/FleetMessages.h"
#include "../patterns/include/Publisher.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"
#include "../transport/include/SocketOptions.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestAlerter
{
public:
    /*
     * Alerter test fixture: an alerter fed by a publisher on an inproc endpoint.
     */
    TestAlerter()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , feedEndpoint(TestSupport::getUniqueInprocEndpoint("alerter-feed"))
        , rulesText("threshold site1. temp above 35 45\nsilence site1. 10\n")
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestAlerter()
    {
        // close the context after every socket of the test
        this->context.reset(nullptr);
    }

    /*
     * Create an alerter of the feed and the rules of the test.
     */
    [[nodiscard]] std::unique_ptr<Alerter::Alerter> createAlerter()
    {
        // expose the object under test to its owner
        return std::unique_ptr<Alerter::Alerter>(
            new Alerter::Alerter(*this->context,
                                 this->mockClock,
                                 WorkerName,
                                 this->feedEndpoint,
                                 std::vector<std::string>({"site1."}),
                                 this->rulesText,
                                 SocketOptions::SocketOptions(),
                                 7));
    }

    // delete copy and move operators
    TestAlerter(const TestAlerter &other) = delete;
    TestAlerter &operator=(const TestAlerter &other) = delete;
    TestAlerter(TestAlerter &&other) noexcept = delete;
    TestAlerter &operator=(TestAlerter &&other) noexcept = delete;

protected:
    static constexpr std::string_view WorkerName = "alerter";      // name of the worker under test
    static constexpr std::chrono::milliseconds StartTime = 1000ms; // steady time of the start
    static constexpr std::chrono::milliseconds StartWallTime
        = 1700000000000ms; // wall time of the start

protected:
    MockClock::MockClock mockClock; // clock that the test moves, read by the worker thread
    std::unique_ptr<Context::Context> context; // context of the test
    const std::string feedEndpoint;            // inproc endpoint of the feed socket
    std::string rulesText;                     // rules of the alerter
};

TEST_CASE_METHOD(TestAlerter,
                 "A sample above the limits gives WARNING then ALARM events",
                 "[Alerter][.][testThresholdEvents]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlerter,
                 "A dropout of a device gives an OFFLINE event",
                 "[Alerter][.][testSilenceEvent]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlerter, "A gap of the feed is counted and reported", "[Alerter][.][testGap]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlerter,
                 "A silent feed is subscribed again with backoff",
                 "[Alerter][.][testResubscribe]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlerter, "Rules that do not parse fail the start", "[Alerter][.][testBadRules]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestAlerter,
                 "Waiting events are bounded and the oldest are dropped and counted",
                 "[Alerter][.][testEventBound]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
