#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/JobClient.h"

using namespace netcom;

class TestJobClient
{
public:
    /*
     * Job client test fixture.
     */
    TestJobClient()
    {
        // NETCOM_STUB
    }
    ~TestJobClient() = default;

    // delete copy and move operators
    TestJobClient(const TestJobClient &other) = delete;
    TestJobClient &operator=(const TestJobClient &other) = delete;
    TestJobClient(TestJobClient &&other) noexcept = delete;
    TestJobClient &operator=(TestJobClient &&other) noexcept = delete;
};
