#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/FirmwareDownloader.h"
#include "../apps/fleet/include/FleetMessages.h"
#include "../apps/fleet/include/FleetSettings.h"
#include "../security/include/Crypto.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestFirmwareDownloader
{
public:
    /*
     * Firmware downloader test fixture: an image, its hash and its chunks.
     */
    TestFirmwareDownloader()
        : image()
    {}
    ~TestFirmwareDownloader() = default;

    // delete copy and move operators
    TestFirmwareDownloader(const TestFirmwareDownloader &other) = delete;
    TestFirmwareDownloader &operator=(const TestFirmwareDownloader &other) = delete;
    TestFirmwareDownloader(TestFirmwareDownloader &&other) noexcept = delete;
    TestFirmwareDownloader &operator=(TestFirmwareDownloader &&other) noexcept = delete;

protected:
    std::vector<uint8_t> image; // image of the rollout
};

TEST_CASE_METHOD(TestFirmwareDownloader,
                 "A newer manifest starts a download, an older or equal one is ignored",
                 "[FirmwareDownloader][.][testManifest]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFirmwareDownloader,
                 "Chunk requests follow the order of the image and never pass the credit window",
                 "[FirmwareDownloader][.][testCreditWindow]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFirmwareDownloader,
                 "Chunks are confirmed in a row and the hash of the whole image activates it",
                 "[FirmwareDownloader][.][testActivation]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFirmwareDownloader,
                 "A wrong hash or a chunk of the wrong size fails the download with a detail",
                 "[FirmwareDownloader][.][testFailure]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFirmwareDownloader,
                 "A dropout forgets the chunks in flight and resumes at the first unconfirmed",
                 "[FirmwareDownloader][.][testResume]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFirmwareDownloader,
                 "A retry report fails the download and frees the image",
                 "[FirmwareDownloader][.][testRetryExhausted]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFirmwareDownloader,
                 "A newer rollout replaces the one in progress",
                 "[FirmwareDownloader][.][testNewerRollout]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
