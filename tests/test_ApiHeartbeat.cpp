#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiHeartbeat
{
public:
    /*
     * ZeroMQ heartbeat API test fixture.
     */
    TestApiHeartbeat()
    {
        // NETCOM_STUB
    }
    ~TestApiHeartbeat() = default;

    // delete copy and move operators
    TestApiHeartbeat(const TestApiHeartbeat &other) = delete;
    TestApiHeartbeat &operator=(const TestApiHeartbeat &other) = delete;
    TestApiHeartbeat(TestApiHeartbeat &&other) noexcept = delete;
    TestApiHeartbeat &operator=(TestApiHeartbeat &&other) noexcept = delete;
};
