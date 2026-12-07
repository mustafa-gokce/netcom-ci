#include <catch2/catch_all.hpp>

#include "../transport/include/Monitor.h"

using namespace netcom;

class TestMonitor
{
public:
    /*
     * Monitor test fixture.
     */
    TestMonitor()
    {
        // NETCOM_STUB
    }
    ~TestMonitor() = default;

    // delete copy and move operators
    TestMonitor(const TestMonitor &other) = delete;
    TestMonitor &operator=(const TestMonitor &other) = delete;
    TestMonitor(TestMonitor &&other) noexcept = delete;
    TestMonitor &operator=(TestMonitor &&other) noexcept = delete;
};
