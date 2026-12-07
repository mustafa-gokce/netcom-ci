#include <catch2/catch_all.hpp>

#include "../transport/include/Proxy.h"

using namespace netcom;

class TestProxy
{
public:
    /*
     * Proxy test fixture.
     */
    TestProxy()
    {
        // NETCOM_STUB
    }
    ~TestProxy() = default;

    // delete copy and move operators
    TestProxy(const TestProxy &other) = delete;
    TestProxy &operator=(const TestProxy &other) = delete;
    TestProxy(TestProxy &&other) noexcept = delete;
    TestProxy &operator=(TestProxy &&other) noexcept = delete;
};
