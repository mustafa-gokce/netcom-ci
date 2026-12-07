#include <catch2/catch_all.hpp>

#include "../patterns/include/WorkerSelector.h"

using namespace netcom;

class TestWorkerSelector
{
public:
    /*
     * Worker selector test fixture.
     */
    TestWorkerSelector()
    {
        // NETCOM_STUB
    }
    ~TestWorkerSelector() = default;

    // delete copy and move operators
    TestWorkerSelector(const TestWorkerSelector &other) = delete;
    TestWorkerSelector &operator=(const TestWorkerSelector &other) = delete;
    TestWorkerSelector(TestWorkerSelector &&other) noexcept = delete;
    TestWorkerSelector &operator=(TestWorkerSelector &&other) noexcept = delete;
};
