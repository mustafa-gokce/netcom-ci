#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiMessage
{
public:
    /*
     * ZeroMQ message API test fixture.
     */
    TestApiMessage()
    {
        // NETCOM_STUB
    }
    ~TestApiMessage() = default;

    // delete copy and move operators
    TestApiMessage(const TestApiMessage &other) = delete;
    TestApiMessage &operator=(const TestApiMessage &other) = delete;
    TestApiMessage(TestApiMessage &&other) noexcept = delete;
    TestApiMessage &operator=(TestApiMessage &&other) noexcept = delete;
};
