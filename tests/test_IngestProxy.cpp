#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/IngestProxy.h"
#include "../apps/fleet/include/TopicAccessTable.h"
#include "../patterns/include/Publisher.h"
#include "../patterns/include/Subscriber.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestIngestProxy
{
public:
    /*
     * Ingest proxy test fixture: a proxy on inproc endpoints, publishers for the devices and subscribers.
     */
    TestIngestProxy()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , ingestEndpoint(TestSupport::getUniqueInprocEndpoint("ingestproxy-ingest"))
        , publicEndpoint(TestSupport::getUniqueInprocEndpoint("ingestproxy-public"))
        , alerterEndpoint(TestSupport::getUniqueInprocEndpoint("ingestproxy-alerter"))
        , ingestProxyConfiguration()
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestIngestProxy()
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
    TestIngestProxy(const TestIngestProxy &other) = delete;
    TestIngestProxy &operator=(const TestIngestProxy &other) = delete;
    TestIngestProxy(TestIngestProxy &&other) noexcept = delete;
    TestIngestProxy &operator=(TestIngestProxy &&other) noexcept = delete;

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

TEST_CASE_METHOD(TestIngestProxy,
                 "Publications go from the XSUB to every matching subscriber of the XPUB",
                 "[IngestProxy][.][testForward]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxy,
                 "Subscriptions flow upstream and one leaving consumer never cancels another",
                 "[IngestProxy][.][testSubscriptionCounting]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxy,
                 "Messages and bytes are counted per prefix up to the maximum prefix count",
                 "[IngestProxy][.][testPrefixCounters]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxy,
                 "A slow public subscriber drops at its high water mark, the fast one does not",
                 "[IngestProxy][.][testPublicDrops]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxy,
                 "The alerter XPUB keeps refused sends in its queue and sends them later",
                 "[IngestProxy][.][testAlerterNodrop]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxy,
                 "A full alerter queue drops and counts",
                 "[IngestProxy][.][testAlerterQueueFull]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxy,
                 "A publish outside the prefix of its User-Id is dropped and counted",
                 "[IngestProxy][.][testForgedTopic]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxy,
                 "A subscription outside its User-Id prefixes is not applied, not forwarded",
                 "[IngestProxy][.][testForeignSubscription]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxy,
                 "A revoked device loses its rights on its open connection with the next table",
                 "[IngestProxy][.][testRevokedConnection]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxy,
                 "A message that is not a topic and an envelope is counted and dropped",
                 "[IngestProxy][.][testMalformed]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
