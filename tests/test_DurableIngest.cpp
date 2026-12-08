#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/DurableIngest.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"
#include "../transport/include/Socket.h"
#include "../transport/include/SocketOptions.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestDurableIngest
{
public:
    /*
     * Durable ingest test fixture: the ingest between a device PUSH and a recorder PULL on inproc endpoints.
     */
    TestDurableIngest()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , inputEndpoint(TestSupport::getUniqueInprocEndpoint("durableingest-input"))
        , outputEndpoint(TestSupport::getUniqueInprocEndpoint("durableingest-output"))
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestDurableIngest()
    {
        // close the context after every socket of the test
        this->context.reset(nullptr);
    }

    /*
     * Create a durable ingest on the endpoints of the test.
     */
    [[nodiscard]] std::unique_ptr<DurableIngest::DurableIngest> createDurableIngest()
    {
        // expose the object under test to its owner
        return std::unique_ptr<DurableIngest::DurableIngest>(
            new DurableIngest::DurableIngest(*this->context,
                                             this->mockClock,
                                             WorkerName,
                                             this->inputEndpoint,
                                             this->outputEndpoint,
                                             SocketOptions::SocketOptions(),
                                             SocketOptions::SocketOptions()));
    }

    // delete copy and move operators
    TestDurableIngest(const TestDurableIngest &other) = delete;
    TestDurableIngest &operator=(const TestDurableIngest &other) = delete;
    TestDurableIngest(TestDurableIngest &&other) noexcept = delete;
    TestDurableIngest &operator=(TestDurableIngest &&other) noexcept = delete;

protected:
    static constexpr std::string_view WorkerName = "durable";      // name of the worker under test
    static constexpr std::chrono::milliseconds StartTime = 1000ms; // steady time of the start
    static constexpr std::chrono::milliseconds StartWallTime
        = 1700000000000ms; // wall time of the start

protected:
    MockClock::MockClock mockClock; // clock that the test moves, read by the worker thread
    std::unique_ptr<Context::Context> context; // context of the test
    const std::string inputEndpoint;           // inproc endpoint of the input socket
    const std::string outputEndpoint;          // inproc endpoint of the output socket
};

TEST_CASE_METHOD(TestDurableIngest,
                 "Batches go from the devices to a recorder in their order",
                 "[DurableIngest][.][testForward]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDurableIngest,
                 "Without a recorder the ingest stops reading and the device sends are refused",
                 "[DurableIngest][.][testBlocksInsteadOfDropping]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDurableIngest,
                 "A recorder that connects late gets every batch that waited",
                 "[DurableIngest][.][testLateRecorder]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDurableIngest,
                 "A batch of a device outside the prefixes of its User-Id is dropped and counted",
                 "[DurableIngest][.][testForgedDevice]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDurableIngest,
                 "Stop ends the loop while a batch waits",
                 "[DurableIngest][.][testStopWhileBlocked]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
