#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/BrokerJournal.h"

using namespace netcom;

class TestBrokerJournal
{
public:
    /*
     * Broker journal test fixture.
     */
    TestBrokerJournal()
    {
        // NETCOM_STUB
    }
    ~TestBrokerJournal() = default;

    // delete copy and move operators
    TestBrokerJournal(const TestBrokerJournal &other) = delete;
    TestBrokerJournal &operator=(const TestBrokerJournal &other) = delete;
    TestBrokerJournal(TestBrokerJournal &&other) noexcept = delete;
    TestBrokerJournal &operator=(TestBrokerJournal &&other) noexcept = delete;
};
