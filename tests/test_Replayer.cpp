#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/RecordingIndex.h"
#include "../apps/fleet/include/ReplayHandler.h"
#include "../apps/fleet/include/Replayer.h"
#include "../message/include/MessageJournal.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestReplayer
{
public:
    /*
     * Replayer test fixture: recordings written with MessageJournal in the directory that CMake creates.
     */
    TestReplayer()
        : directory(NETCOM_TEST_FLEET_DIRECTORY)
    {}
    ~TestReplayer() = default;

    // delete copy and move operators
    TestReplayer(const TestReplayer &other) = delete;
    TestReplayer &operator=(const TestReplayer &other) = delete;
    TestReplayer(TestReplayer &&other) noexcept = delete;
    TestReplayer &operator=(TestReplayer &&other) noexcept = delete;

protected:
    const std::string directory; // directory of the recording, it exists
};

TEST_CASE_METHOD(TestReplayer,
                 "Every record of every file comes back in its order",
                 "[Replayer][.][testReplayAll]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestReplayer,
                 "Records come at their original pace divided by the speed",
                 "[Replayer][.][testPacing]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestReplayer,
                 "Speed 0 replays as fast as the records can be read",
                 "[Replayer][.][testFastReplay]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestReplayer,
                 "One corrupt byte skips one record, reports its offset and the replay resumes",
                 "[Replayer][.][testCorruptRecord]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestReplayer,
                 "A torn tail at the end of a file is skipped and the next file is read",
                 "[Replayer][.][testTornTail]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestReplayer,
                 "A file of the index that is missing is reported and skipped",
                 "[Replayer][.][testMissingFile]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
