#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiMonitor
{
public:
    /*
     * ZeroMQ monitor API test fixture.
     */
    TestApiMonitor()
    {
        // NETCOM_STUB
    }
    ~TestApiMonitor() = default;

    // delete copy and move operators
    TestApiMonitor(const TestApiMonitor &other) = delete;
    TestApiMonitor &operator=(const TestApiMonitor &other) = delete;
    TestApiMonitor(TestApiMonitor &&other) noexcept = delete;
    TestApiMonitor &operator=(TestApiMonitor &&other) noexcept = delete;
};
