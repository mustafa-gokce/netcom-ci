#include <catch2/catch_all.hpp>

#include "../patterns/include/RouterServer.h"

using namespace netcom;

class TestRouterServer
{
public:
    /*
     * Router server test fixture.
     */
    TestRouterServer()
    {
        // NETCOM_STUB
    }
    ~TestRouterServer() = default;

    // delete copy and move operators
    TestRouterServer(const TestRouterServer &other) = delete;
    TestRouterServer &operator=(const TestRouterServer &other) = delete;
    TestRouterServer(TestRouterServer &&other) noexcept = delete;
    TestRouterServer &operator=(TestRouterServer &&other) noexcept = delete;
};
