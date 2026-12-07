#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiRequestReply
{
public:
    /*
     * ZeroMQ request-reply API test fixture.
     */
    TestApiRequestReply()
    {
        // NETCOM_STUB
    }
    ~TestApiRequestReply() = default;

    // delete copy and move operators
    TestApiRequestReply(const TestApiRequestReply &other) = delete;
    TestApiRequestReply &operator=(const TestApiRequestReply &other) = delete;
    TestApiRequestReply(TestApiRequestReply &&other) noexcept = delete;
    TestApiRequestReply &operator=(TestApiRequestReply &&other) noexcept = delete;
};
