#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/common/include/TerminalSequence.h"
#include "../apps/fleet/include/Dashboard.h"
#include "../apps/fleet/include/FleetSettings.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestDashboard
{
public:
    /*
     * Dashboard test fixture, the model is pure.
     */
    TestDashboard()
        : dashboard("site1.", 4)
    {}
    ~TestDashboard() = default;

    // delete copy and move operators
    TestDashboard(const TestDashboard &other) = delete;
    TestDashboard &operator=(const TestDashboard &other) = delete;
    TestDashboard(TestDashboard &&other) noexcept = delete;
    TestDashboard &operator=(TestDashboard &&other) noexcept = delete;

protected:
    Dashboard::Dashboard dashboard; // model under test
};

TEST_CASE_METHOD(TestDashboard,
                 "A sample becomes the newest value of its row and joins its history",
                 "[Dashboard][.][testRows]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDashboard,
                 "The sparkline maps the lowest value to the first character, the highest last",
                 "[Dashboard][.][testSparkline]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDashboard,
                 "The frame holds the title, the rows and the status line within the terminal",
                 "[Dashboard][.][testFrame]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDashboard,
                 "A topic beyond the maximum row count is counted and not shown",
                 "[Dashboard][.][testOverflow]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDashboard,
                 "Gaps and skipped messages are counted per row and in the status line",
                 "[Dashboard][.][testGapsAndSkipped]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestDashboard,
                 "A frame for a terminal smaller than the header still fits",
                 "[Dashboard][.][testTinyTerminal]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
