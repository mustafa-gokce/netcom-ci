#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/ServiceQueue.h"

using namespace netcom;

class TestServiceQueue
{
public:
    /*
     * Service queue test fixture.
     */
    TestServiceQueue()
    {
        // NETCOM_STUB
    }
    ~TestServiceQueue() = default;

    // delete copy and move operators
    TestServiceQueue(const TestServiceQueue &other) = delete;
    TestServiceQueue &operator=(const TestServiceQueue &other) = delete;
    TestServiceQueue(TestServiceQueue &&other) noexcept = delete;
    TestServiceQueue &operator=(TestServiceQueue &&other) noexcept = delete;
};
