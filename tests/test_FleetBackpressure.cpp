#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/FleetSettings.h"
#include "../apps/fleet/include/IngestProxy.h"
#include "../patterns/include/Publisher.h"
#include "../patterns/include/Subscriber.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestFleetBackpressure
{
public:
    /*
     * Backpressure test fixture: a proxy with a fast, a slow and a lossless subscriber.
     */
    TestFleetBackpressure()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , ingestEndpoint(TestSupport::getUniqueInprocEndpoint("fleetbackpressure-ingest"))
        , publicEndpoint(TestSupport::getUniqueInprocEndpoint("fleetbackpressure-public"))
        , alerterEndpoint(TestSupport::getUniqueInprocEndpoint("fleetbackpressure-alerter"))
        , ingestProxyConfiguration()
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestFleetBackpressure()
    {
        // close the context after every socket of the test
        this->context.reset(nullptr);
    }

    /*
     * Create a proxy of the configuration of the test.
     */
    [[nodiscard]] std::unique_ptr<IngestProxy::IngestProxy> createIngestProxy()
    {
        // expose the object under test to its owner
        return std::unique_ptr<IngestProxy::IngestProxy>(
            new IngestProxy::IngestProxy(*this->context,
                                         this->mockClock,
                                         WorkerName,
                                         this->ingestProxyConfiguration));
    }

    // delete copy and move operators
    TestFleetBackpressure(const TestFleetBackpressure &other) = delete;
    TestFleetBackpressure &operator=(const TestFleetBackpressure &other) = delete;
    TestFleetBackpressure(TestFleetBackpressure &&other) noexcept = delete;
    TestFleetBackpressure &operator=(TestFleetBackpressure &&other) noexcept = delete;

protected:
    static constexpr std::string_view WorkerName = "proxy";        // name of the worker under test
    static constexpr std::chrono::milliseconds StartTime = 1000ms; // steady time of the start
    static constexpr std::chrono::milliseconds StartWallTime
        = 1700000000000ms; // wall time of the start

protected:
    MockClock::MockClock mockClock; // clock that the test moves, read by the worker thread
    std::unique_ptr<Context::Context> context; // context of the test
    const std::string ingestEndpoint;          // inproc endpoint of the ingest socket
    const std::string publicEndpoint;          // inproc endpoint of the public socket
    const std::string alerterEndpoint;         // inproc endpoint of the alerter socket
    IngestProxy::IngestProxyConfiguration ingestProxyConfiguration; // configuration of the proxy
};

TEST_CASE_METHOD(TestFleetBackpressure,
                 "The high water marks of the consumer classes follow from rate times delay",
                 "[FleetBackpressure][.][testHighWaterMarkArithmetic]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetBackpressure,
                 "A slow subscriber never slows a fast one",
                 "[FleetBackpressure][.][testSlowNeverSlowsFast]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetBackpressure,
                 "A subscriber counts gaps and gives up past its lag limit with a report",
                 "[FleetBackpressure][.][testSuicidalSnail]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetBackpressure,
                 "Conflate keeps the newest single-frame message of one topic",
                 "[FleetBackpressure][.][testConflatedOneTopic]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetBackpressure,
                 "A last value table keeps the newest value of many topics with a bounded queue",
                 "[FleetBackpressure][.][testLastValueTable]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetBackpressure,
                 "Immediate keeps a PUSH from queueing to a peer that is not connected",
                 "[FleetBackpressure][.][testImmediate]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
