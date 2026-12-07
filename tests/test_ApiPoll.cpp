#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiPoll
{
public:
    /*
     * ZeroMQ poll API test fixture.
     */
    TestApiPoll()
    {
        // NETCOM_STUB
    }
    ~TestApiPoll() = default;

    // delete copy and move operators
    TestApiPoll(const TestApiPoll &other) = delete;
    TestApiPoll &operator=(const TestApiPoll &other) = delete;
    TestApiPoll(TestApiPoll &&other) noexcept = delete;
    TestApiPoll &operator=(TestApiPoll &&other) noexcept = delete;
};
