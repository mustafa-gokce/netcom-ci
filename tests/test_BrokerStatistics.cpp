#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/BrokerStatistics.h"

using namespace netcom;

class TestBrokerStatistics
{
public:
    /*
     * Broker statistics test fixture.
     */
    TestBrokerStatistics()
    {
        // NETCOM_STUB
    }
    ~TestBrokerStatistics() = default;

    // delete copy and move operators
    TestBrokerStatistics(const TestBrokerStatistics &other) = delete;
    TestBrokerStatistics &operator=(const TestBrokerStatistics &other) = delete;
    TestBrokerStatistics(TestBrokerStatistics &&other) noexcept = delete;
    TestBrokerStatistics &operator=(TestBrokerStatistics &&other) noexcept = delete;
};
