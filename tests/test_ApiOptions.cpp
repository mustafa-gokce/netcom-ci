#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiOptions
{
public:
    /*
     * ZeroMQ socket option API test fixture.
     */
    TestApiOptions()
    {
        // NETCOM_STUB
    }
    ~TestApiOptions() = default;

    // delete copy and move operators
    TestApiOptions(const TestApiOptions &other) = delete;
    TestApiOptions &operator=(const TestApiOptions &other) = delete;
    TestApiOptions(TestApiOptions &&other) noexcept = delete;
    TestApiOptions &operator=(TestApiOptions &&other) noexcept = delete;
};
