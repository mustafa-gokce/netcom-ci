#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/Broker.h"

using namespace netcom;

class TestBrokerLiveness
{
public:
    /*
     * Broker liveness test fixture.
     */
    TestBrokerLiveness()
    {
        // NETCOM_STUB
    }
    ~TestBrokerLiveness() = default;

    // delete copy and move operators
    TestBrokerLiveness(const TestBrokerLiveness &other) = delete;
    TestBrokerLiveness &operator=(const TestBrokerLiveness &other) = delete;
    TestBrokerLiveness(TestBrokerLiveness &&other) noexcept = delete;
    TestBrokerLiveness &operator=(TestBrokerLiveness &&other) noexcept = delete;
};
