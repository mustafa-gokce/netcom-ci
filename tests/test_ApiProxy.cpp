#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiProxy
{
public:
    /*
     * ZeroMQ proxy API test fixture.
     */
    TestApiProxy()
    {
        // NETCOM_STUB
    }
    ~TestApiProxy() = default;

    // delete copy and move operators
    TestApiProxy(const TestApiProxy &other) = delete;
    TestApiProxy &operator=(const TestApiProxy &other) = delete;
    TestApiProxy(TestApiProxy &&other) noexcept = delete;
    TestApiProxy &operator=(TestApiProxy &&other) noexcept = delete;
};
