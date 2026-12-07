#include <catch2/catch_all.hpp>

#include "../patterns/include/WorkerPool.h"

using namespace netcom;

class TestWorkerPool
{
public:
    /*
     * Worker pool test fixture.
     */
    TestWorkerPool()
    {
        // NETCOM_STUB
    }
    ~TestWorkerPool() = default;

    // delete copy and move operators
    TestWorkerPool(const TestWorkerPool &other) = delete;
    TestWorkerPool &operator=(const TestWorkerPool &other) = delete;
    TestWorkerPool(TestWorkerPool &&other) noexcept = delete;
    TestWorkerPool &operator=(TestWorkerPool &&other) noexcept = delete;
};
