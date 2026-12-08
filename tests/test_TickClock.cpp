#include <catch2/catch_all.hpp>

#include "../apps/arena/include/TickClock.h"
#include "../tests/MockClock.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestTickClock
{
public:
    /*
     * Tick clock test fixture.
     */
    TestTickClock()
    {
        // NETCOM_STUB
    }
    ~TestTickClock() = default;

    // delete copy and move operators
    TestTickClock(const TestTickClock &other) = delete;
    TestTickClock &operator=(const TestTickClock &other) = delete;
    TestTickClock(TestTickClock &&other) noexcept = delete;
    TestTickClock &operator=(TestTickClock &&other) noexcept = delete;
};
