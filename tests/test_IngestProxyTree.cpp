#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/IngestProxy.h"
#include "../patterns/include/Publisher.h"
#include "../patterns/include/ShardMap.h"
#include "../patterns/include/Subscriber.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestIngestProxyTree
{
public:
    /*
     * Proxy tree test fixture: two regional proxies feeding a central one over inproc endpoints.
     */
    TestIngestProxyTree()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , centralIngestEndpoint(
              TestSupport::getUniqueInprocEndpoint("ingestproxytree-centralingest"))
        , centralPublicEndpoint(
              TestSupport::getUniqueInprocEndpoint("ingestproxytree-centralpublic"))
        , ingestProxyConfiguration()
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestIngestProxyTree()
    {
        // close the context after every socket of the test
        this->context.reset(nullptr);
    }

    /*
     * Create the central proxy of the configuration of the test.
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
    TestIngestProxyTree(const TestIngestProxyTree &other) = delete;
    TestIngestProxyTree &operator=(const TestIngestProxyTree &other) = delete;
    TestIngestProxyTree(TestIngestProxyTree &&other) noexcept = delete;
    TestIngestProxyTree &operator=(TestIngestProxyTree &&other) noexcept = delete;

protected:
    static constexpr std::string_view WorkerName = "central";      // name of the worker under test
    static constexpr std::chrono::milliseconds StartTime = 1000ms; // steady time of the start
    static constexpr std::chrono::milliseconds StartWallTime
        = 1700000000000ms; // wall time of the start

protected:
    MockClock::MockClock mockClock; // clock that the test moves, read by the worker thread
    std::unique_ptr<Context::Context> context; // context of the test
    const std::string centralIngestEndpoint;   // inproc endpoint of the centralIngest socket
    const std::string centralPublicEndpoint;   // inproc endpoint of the centralPublic socket
    IngestProxy::IngestProxyConfiguration
        ingestProxyConfiguration; // configuration of the central proxy
};

TEST_CASE_METHOD(TestIngestProxyTree,
                 "A subscriber of the central proxy gets the publications of both regions",
                 "[IngestProxyTree][.][testTwoTiers]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxyTree,
                 "A subscription travels from the central proxy down to the regional XSUB",
                 "[IngestProxyTree][.][testSubscriptionDownTheTree]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxyTree,
                 "Topics are sharded over the regional proxies by prefix and stay there",
                 "[IngestProxyTree][.][testTopicShards]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestIngestProxyTree,
                 "A regional proxy restart is a gap for the subscribers of the central proxy",
                 "[IngestProxyTree][.][testRegionalRestart]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
