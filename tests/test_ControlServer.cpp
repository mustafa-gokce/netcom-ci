#include <catch2/catch_all.hpp>

#include "../patterns/include/ControlClient.h"
#include "../patterns/include/ControlServer.h"

using namespace netcom;

class TestControlServer
{
public:
    /*
     * Control server test fixture.
     */
    TestControlServer()
    {
        // NETCOM_STUB
    }
    ~TestControlServer() = default;

    // delete copy and move operators
    TestControlServer(const TestControlServer &other) = delete;
    TestControlServer &operator=(const TestControlServer &other) = delete;
    TestControlServer(TestControlServer &&other) noexcept = delete;
    TestControlServer &operator=(TestControlServer &&other) noexcept = delete;
};
