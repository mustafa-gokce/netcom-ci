#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/Worker.h"

using namespace netcom;

class TestWorker
{
public:
    /*
     * Worker test fixture.
     */
    TestWorker()
    {
        // NETCOM_STUB
    }
    ~TestWorker() = default;

    // delete copy and move operators
    TestWorker(const TestWorker &other) = delete;
    TestWorker &operator=(const TestWorker &other) = delete;
    TestWorker(TestWorker &&other) noexcept = delete;
    TestWorker &operator=(TestWorker &&other) noexcept = delete;
};
