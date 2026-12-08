#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/FleetMessages.h"
#include "../apps/fleet/include/FleetSettings.h"
#include "../apps/fleet/include/RecordWriter.h"
#include "../apps/fleet/include/Recorder.h"
#include "../apps/fleet/include/RecordingIndex.h"
#include "../message/include/MessageJournal.h"
#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"
#include "../transport/include/Context.h"
#include "../transport/include/Socket.h"
#include "../transport/include/SocketOptions.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestRecorder
{
public:
    /*
     * Recorder test fixture: a recorder on an inproc source in the directory that CMake creates.
     */
    TestRecorder()
        : mockClock(StartTime, StartWallTime)
        , context(nullptr)
        , sourceEndpoint(TestSupport::getUniqueInprocEndpoint("recorder-source"))
        , directory(NETCOM_TEST_FLEET_DIRECTORY)
        , rotateSize(FleetSettings::MINIMUM_ROTATE_SIZE)
    {
        // initialize context
        this->context.reset(new Context::Context());
    }
    ~TestRecorder()
    {
        // close the context after every socket of the test
        this->context.reset(nullptr);
    }

    /*
     * Create a recorder of the source of the test.
     */
    [[nodiscard]] std::unique_ptr<Recorder::Recorder> createRecorder()
    {
        // expose the object under test to its owner
        return std::unique_ptr<Recorder::Recorder>(
            new Recorder::Recorder(*this->context,
                                   this->mockClock,
                                   WorkerName,
                                   std::vector<std::string>({this->sourceEndpoint}),
                                   this->directory,
                                   this->rotateSize,
                                   SocketOptions::SocketOptions()));
    }

    // delete copy and move operators
    TestRecorder(const TestRecorder &other) = delete;
    TestRecorder &operator=(const TestRecorder &other) = delete;
    TestRecorder(TestRecorder &&other) noexcept = delete;
    TestRecorder &operator=(TestRecorder &&other) noexcept = delete;

protected:
    static constexpr std::string_view WorkerName = "recorder";     // name of the worker under test
    static constexpr std::chrono::milliseconds StartTime = 1000ms; // steady time of the start
    static constexpr std::chrono::milliseconds StartWallTime
        = 1700000000000ms; // wall time of the start

protected:
    MockClock::MockClock mockClock; // clock that the test moves, read by the worker thread
    std::unique_ptr<Context::Context> context; // context of the test
    const std::string sourceEndpoint;          // inproc endpoint of the source socket
    const std::string directory;               // directory of the recording, it exists
    uint64_t rotateSize;                       // bytes after which the journal rotates
};

TEST_CASE_METHOD(TestRecorder,
                 "Every batch of the source becomes one record of the journal in its order",
                 "[Recorder][.][testRecord]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRecorder,
                 "The journal rotates at the rotate size and the index names every file",
                 "[Recorder][.][testRotation]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRecorder,
                 "Stop flushes the journal and saves the index, nothing received is lost",
                 "[Recorder][.][testStopFlushes]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRecorder,
                 "The writer thread gets the batches over inproc, a full writer stops receiving",
                 "[Recorder][.][testBlackBoxShape]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRecorder,
                 "A message that is not a batch is counted and dropped",
                 "[Recorder][.][testMalformed]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRecorder,
                 "A new run continues the index and the file numbers of the last one",
                 "[Recorder][.][testRestart]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
