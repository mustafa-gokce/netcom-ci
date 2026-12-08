#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/RolloutPlan.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestRolloutPlan
{
public:
    /*
     * Rollout plan test fixture, the plan is pure.
     */
    TestRolloutPlan()
        : rolloutPlan(5)
    {}
    ~TestRolloutPlan() = default;

    // delete copy and move operators
    TestRolloutPlan(const TestRolloutPlan &other) = delete;
    TestRolloutPlan &operator=(const TestRolloutPlan &other) = delete;
    TestRolloutPlan(TestRolloutPlan &&other) noexcept = delete;
    TestRolloutPlan &operator=(TestRolloutPlan &&other) noexcept = delete;

protected:
    RolloutPlan::RolloutPlan rolloutPlan; // plan under test
};

TEST_CASE_METHOD(TestRolloutPlan,
                 "The plan canary:site1,waves:site2..site4 gives a canary and one wave per site",
                 "[RolloutPlan][.][testParse]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutPlan,
                 "A site in two waves, a reversed range or an unknown word refuses the plan",
                 "[RolloutPlan][.][testParseErrors]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutPlan,
                 "A site finds its wave and a site outside the plan finds none",
                 "[RolloutPlan][.][testWaveOfSite]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestRolloutPlan,
                 "A wave halts when its failed devices pass the halt percent, and not on the limit",
                 "[RolloutPlan][.][testHaltRule]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
