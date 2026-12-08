#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/FleetDefinitions.h"
#include "../apps/fleet/include/FleetSettings.h"
#include "../apps/fleet/include/LegacyFrameDecoder.h"
#include "../core/include/Definitions.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestLegacyFrameDecoder
{
public:
    /*
     * Legacy frame decoder test fixture.
     */
    TestLegacyFrameDecoder()
        : legacyFrameDecoder(FleetSettings::MAXIMUM_LEGACY_BUFFER_SIZE)
    {}
    ~TestLegacyFrameDecoder() = default;

    // delete copy and move operators
    TestLegacyFrameDecoder(const TestLegacyFrameDecoder &other) = delete;
    TestLegacyFrameDecoder &operator=(const TestLegacyFrameDecoder &other) = delete;
    TestLegacyFrameDecoder(TestLegacyFrameDecoder &&other) noexcept = delete;
    TestLegacyFrameDecoder &operator=(TestLegacyFrameDecoder &&other) noexcept = delete;

protected:
    LegacyFrameDecoder::LegacyFrameDecoder legacyFrameDecoder; // decoder under test
};

TEST_CASE_METHOD(TestLegacyFrameDecoder,
                 "A frame survives the round trip with sync bytes, little-endian fields and CRC32",
                 "[LegacyFrameDecoder][.][testRoundTrip]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyFrameDecoder,
                 "One frame split over two reads and two frames in one read are both reassembled",
                 "[LegacyFrameDecoder][.][testSplitAndMerged]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyFrameDecoder,
                 "Bytes before the sync bytes are skipped and counted",
                 "[LegacyFrameDecoder][.][testGarbage]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyFrameDecoder,
                 "A frame that fails its CRC32 is skipped and the next frame is found",
                 "[LegacyFrameDecoder][.][testCrcError]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyFrameDecoder,
                 "A payload length above the maximum is TOO_LARGE",
                 "[LegacyFrameDecoder][.][testTooLarge]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyFrameDecoder,
                 "Bytes beyond the maximum buffer size are refused",
                 "[LegacyFrameDecoder][.][testBufferLimit]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestLegacyFrameDecoder,
                 "A legacy sample survives the round trip, a payload of another size is refused",
                 "[LegacyFrameDecoder][.][testLegacySample]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
