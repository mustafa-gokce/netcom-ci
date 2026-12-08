#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/BrokerPair.h"

using namespace netcom;

class TestBrokerPair
{
public:
    /*
     * Broker pair test fixture.
     */
    TestBrokerPair()
    {
        // NETCOM_STUB
    }
    ~TestBrokerPair() = default;

    // delete copy and move operators
    TestBrokerPair(const TestBrokerPair &other) = delete;
    TestBrokerPair &operator=(const TestBrokerPair &other) = delete;
    TestBrokerPair(TestBrokerPair &&other) noexcept = delete;
    TestBrokerPair &operator=(TestBrokerPair &&other) noexcept = delete;
};
