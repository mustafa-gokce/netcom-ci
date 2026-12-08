#include <catch2/catch_all.hpp>

#include "../apps/arena/include/InputQueue.h"

using namespace netcom;
using namespace std::chrono_literals;

class TestInputQueue
{
public:
    /*
     * Input queue test fixture.
     */
    TestInputQueue()
    {
        // NETCOM_STUB
    }
    ~TestInputQueue() = default;

    // delete copy and move operators
    TestInputQueue(const TestInputQueue &other) = delete;
    TestInputQueue &operator=(const TestInputQueue &other) = delete;
    TestInputQueue(TestInputQueue &&other) noexcept = delete;
    TestInputQueue &operator=(TestInputQueue &&other) noexcept = delete;
};
