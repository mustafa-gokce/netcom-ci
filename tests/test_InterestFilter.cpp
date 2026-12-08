#include <catch2/catch_all.hpp>

#include "../apps/arena/include/InterestFilter.h"
#include "../apps/arena/include/World.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestInterestFilter
{
public:
    /*
     * Interest filter test fixture.
     */
    TestInterestFilter()
    {
        // NETCOM_STUB
    }
    ~TestInterestFilter() = default;

    // delete copy and move operators
    TestInterestFilter(const TestInterestFilter &other) = delete;
    TestInterestFilter &operator=(const TestInterestFilter &other) = delete;
    TestInterestFilter(TestInterestFilter &&other) noexcept = delete;
    TestInterestFilter &operator=(TestInterestFilter &&other) noexcept = delete;
};
