#include <catch2/catch_all.hpp>

#include "../patterns/include/HeartbeatTracker.h"

using namespace netcom;

class TestHeartbeatTracker
{
public:
    /*
     * Heartbeat tracker test fixture.
     */
    TestHeartbeatTracker()
    {
        // NETCOM_STUB
    }
    ~TestHeartbeatTracker() = default;

    // delete copy and move operators
    TestHeartbeatTracker(const TestHeartbeatTracker &other) = delete;
    TestHeartbeatTracker &operator=(const TestHeartbeatTracker &other) = delete;
    TestHeartbeatTracker(TestHeartbeatTracker &&other) noexcept = delete;
    TestHeartbeatTracker &operator=(TestHeartbeatTracker &&other) noexcept = delete;
};
