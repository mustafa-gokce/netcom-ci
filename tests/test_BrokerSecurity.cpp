#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/BrokerSecurity.h"

using namespace netcom;

class TestBrokerSecurity
{
public:
    /*
     * Broker security test fixture.
     */
    TestBrokerSecurity()
    {
        // NETCOM_STUB
    }
    ~TestBrokerSecurity() = default;

    // delete copy and move operators
    TestBrokerSecurity(const TestBrokerSecurity &other) = delete;
    TestBrokerSecurity &operator=(const TestBrokerSecurity &other) = delete;
    TestBrokerSecurity(TestBrokerSecurity &&other) noexcept = delete;
    TestBrokerSecurity &operator=(TestBrokerSecurity &&other) noexcept = delete;
};
