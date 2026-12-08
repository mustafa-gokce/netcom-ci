#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/FleetDefinitions.h"
#include "../apps/fleet/include/FleetMessages.h"
#include "../apps/fleet/include/FleetSettings.h"
#include "../core/include/Definitions.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestFleetMessages
{
public:
    /*
     * Fleet messages test fixture: samples of every sensor kind and a reader of the golden files.
     */
    TestFleetMessages()
        : sampleValues()
    {}
    ~TestFleetMessages() = default;

    // delete copy and move operators
    TestFleetMessages(const TestFleetMessages &other) = delete;
    TestFleetMessages &operator=(const TestFleetMessages &other) = delete;
    TestFleetMessages(TestFleetMessages &&other) noexcept = delete;
    TestFleetMessages &operator=(TestFleetMessages &&other) noexcept = delete;

protected:
    std::vector<FleetMessages::SampleValue> sampleValues; // samples of every sensor kind
};

TEST_CASE_METHOD(TestFleetMessages,
                 "A sample survives the round trip in both value encodings",
                 "[FleetMessages][.][testSampleRoundTrip]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "A sample of an unknown sensor kind decodes as UNKNOWN and is never an error",
                 "[FleetMessages][.][testSampleUnknownKind]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "Row and column batches give back the samples within their number precision",
                 "[FleetMessages][.][testBatchLayouts]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "Column bytes are little-endian with the stated element type",
                 "[FleetMessages][.][testColumnBytes]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "A batch beyond its sample count, delta width or number range is refused",
                 "[FleetMessages][.][testBatchLimits]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "Unknown columns and rows are skipped and counted, malformed ones refuse it",
                 "[FleetMessages][.][testTolerantDecoding]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "Registry updates, snapshot pages and heartbeats keep every field",
                 "[FleetMessages][.][testRegistryMessages]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "A manifest whose chunk count does not follow from its sizes is malformed",
                 "[FleetMessages][.][testManifest]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "Chunk requests, chunks and rollout statuses keep every field",
                 "[FleetMessages][.][testRolloutMessages]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "Every message refuses a truncated body and a body of another type",
                 "[FleetMessages][.][testTruncatedAndForeign]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "The bytes of every message equal its golden file of tests/test_data/fleet",
                 "[FleetMessages][.][testGoldenFiles]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetMessages,
                 "The map form and JSON of a batch are larger than the array form",
                 "[FleetMessages][.][testSizes]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
