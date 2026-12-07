#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiStream
{
public:
    /*
     * ZeroMQ stream API test fixture.
     */
    TestApiStream()
    {
        // NETCOM_STUB
    }
    ~TestApiStream() = default;

    // delete copy and move operators
    TestApiStream(const TestApiStream &other) = delete;
    TestApiStream &operator=(const TestApiStream &other) = delete;
    TestApiStream(TestApiStream &&other) noexcept = delete;
    TestApiStream &operator=(TestApiStream &&other) noexcept = delete;
};
