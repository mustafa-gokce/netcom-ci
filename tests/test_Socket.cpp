#include <catch2/catch_all.hpp>

#include "../transport/include/Socket.h"

using namespace netcom;

class TestSocket
{
public:
    /*
     * Socket test fixture.
     */
    TestSocket()
    {
        // NETCOM_STUB
    }
    ~TestSocket() = default;

    // delete copy and move operators
    TestSocket(const TestSocket &other) = delete;
    TestSocket &operator=(const TestSocket &other) = delete;
    TestSocket(TestSocket &&other) noexcept = delete;
    TestSocket &operator=(TestSocket &&other) noexcept = delete;
};
