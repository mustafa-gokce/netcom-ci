#include <catch2/catch_all.hpp>

#include "../patterns/include/RequestClient.h"

using namespace netcom;

class TestRequestClient
{
public:
    /*
     * Request client test fixture.
     */
    TestRequestClient()
    {
        // NETCOM_STUB
    }
    ~TestRequestClient() = default;

    // delete copy and move operators
    TestRequestClient(const TestRequestClient &other) = delete;
    TestRequestClient &operator=(const TestRequestClient &other) = delete;
    TestRequestClient(TestRequestClient &&other) noexcept = delete;
    TestRequestClient &operator=(TestRequestClient &&other) noexcept = delete;
};
