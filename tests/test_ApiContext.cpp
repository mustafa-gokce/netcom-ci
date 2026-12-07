#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiContext
{
public:
    /*
     * ZeroMQ context API test fixture.
     */
    TestApiContext()
    {
        // NETCOM_STUB
    }
    ~TestApiContext() = default;

    // delete copy and move operators
    TestApiContext(const TestApiContext &other) = delete;
    TestApiContext &operator=(const TestApiContext &other) = delete;
    TestApiContext(TestApiContext &&other) noexcept = delete;
    TestApiContext &operator=(TestApiContext &&other) noexcept = delete;
};
