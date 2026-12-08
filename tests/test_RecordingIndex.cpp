#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/FleetSettings.h"
#include "../apps/fleet/include/RecordingIndex.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestRecordingIndex
{
public:
    /*
     * Recording index test fixture: the directory that CMake creates for the recordings of the tests.
     */
    TestRecordingIndex()
        : directory(NETCOM_TEST_FLEET_DIRECTORY)
    {}
    ~TestRecordingIndex() = default;

    // delete copy and move operators
    TestRecordingIndex(const TestRecordingIndex &other) = delete;
    TestRecordingIndex &operator=(const TestRecordingIndex &other) = delete;
    TestRecordingIndex(TestRecordingIndex &&other) noexcept = delete;
    TestRecordingIndex &operator=(TestRecordingIndex &&other) noexcept = delete;

protected:
    const std::string directory; // directory of the recording, it exists
};

TEST_CASE_METHOD(TestRecordingIndex,
                 "A saved index loads with the same files, counts and times",
                 "[RecordingIndex][.][testSaveAndLoad]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRecordingIndex,
                 "A missing index with its temporary file loads from the temporary file",
                 "[RecordingIndex][.][testTemporaryFallback]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRecordingIndex,
                 "A directory without either gives an empty index",
                 "[RecordingIndex][.][testEmptyDirectory]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRecordingIndex,
                 "A line that is not an index line refuses the index",
                 "[RecordingIndex][.][testCorruptIndex]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRecordingIndex,
                 "The oldest files beyond the maximum are removed from the disk and the index",
                 "[RecordingIndex][.][testRetention]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRecordingIndex,
                 "File names grow with the file number and continue after a load",
                 "[RecordingIndex][.][testFileNames]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
