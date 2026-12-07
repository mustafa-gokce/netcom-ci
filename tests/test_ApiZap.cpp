#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiZap
{
public:
    /*
     * ZeroMQ ZAP API test fixture.
     */
    TestApiZap()
    {
        // NETCOM_STUB
    }
    ~TestApiZap() = default;

    // delete copy and move operators
    TestApiZap(const TestApiZap &other) = delete;
    TestApiZap &operator=(const TestApiZap &other) = delete;
    TestApiZap(TestApiZap &&other) noexcept = delete;
    TestApiZap &operator=(TestApiZap &&other) noexcept = delete;
};
