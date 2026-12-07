#include <catch2/catch_all.hpp>

#include "../tests/MockClock.h"
#include "../tests/TestSupport.h"

using namespace netcom;

class TestSleepFree
{
public:
    /*
     * Sleep-free test fixture.
     */
    TestSleepFree()
    {
        // NETCOM_STUB
    }
    ~TestSleepFree() = default;

    // delete copy and move operators
    TestSleepFree(const TestSleepFree &other) = delete;
    TestSleepFree &operator=(const TestSleepFree &other) = delete;
    TestSleepFree(TestSleepFree &&other) noexcept = delete;
    TestSleepFree &operator=(TestSleepFree &&other) noexcept = delete;
};
