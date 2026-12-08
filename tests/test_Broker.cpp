#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/Broker.h"

using namespace netcom;

class TestBroker
{
public:
    /*
     * Broker test fixture.
     */
    TestBroker()
    {
        // NETCOM_STUB
    }
    ~TestBroker() = default;

    // delete copy and move operators
    TestBroker(const TestBroker &other) = delete;
    TestBroker &operator=(const TestBroker &other) = delete;
    TestBroker(TestBroker &&other) noexcept = delete;
    TestBroker &operator=(TestBroker &&other) noexcept = delete;
};
