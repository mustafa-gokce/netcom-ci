#include <catch2/catch_all.hpp>

#include "../transport/include/Poller.h"

using namespace netcom;

class TestPoller
{
public:
    /*
     * Poller test fixture.
     */
    TestPoller()
    {
        // NETCOM_STUB
    }
    ~TestPoller() = default;

    // delete copy and move operators
    TestPoller(const TestPoller &other) = delete;
    TestPoller &operator=(const TestPoller &other) = delete;
    TestPoller(TestPoller &&other) noexcept = delete;
    TestPoller &operator=(TestPoller &&other) noexcept = delete;
};
