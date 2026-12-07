#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiPubSub
{
public:
    /*
     * ZeroMQ publish-subscribe API test fixture.
     */
    TestApiPubSub()
    {
        // NETCOM_STUB
    }
    ~TestApiPubSub() = default;

    // delete copy and move operators
    TestApiPubSub(const TestApiPubSub &other) = delete;
    TestApiPubSub &operator=(const TestApiPubSub &other) = delete;
    TestApiPubSub(TestApiPubSub &&other) noexcept = delete;
    TestApiPubSub &operator=(TestApiPubSub &&other) noexcept = delete;
};
