#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiTransport
{
public:
    /*
     * ZeroMQ transport API test fixture.
     */
    TestApiTransport()
    {
        // NETCOM_STUB
    }
    ~TestApiTransport() = default;

    // delete copy and move operators
    TestApiTransport(const TestApiTransport &other) = delete;
    TestApiTransport &operator=(const TestApiTransport &other) = delete;
    TestApiTransport(TestApiTransport &&other) noexcept = delete;
    TestApiTransport &operator=(TestApiTransport &&other) noexcept = delete;
};
