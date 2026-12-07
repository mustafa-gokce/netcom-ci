#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiSocketPairs
{
public:
    /*
     * ZeroMQ socket pair API test fixture.
     */
    TestApiSocketPairs()
    {
        // NETCOM_STUB
    }
    ~TestApiSocketPairs() = default;

    // delete copy and move operators
    TestApiSocketPairs(const TestApiSocketPairs &other) = delete;
    TestApiSocketPairs &operator=(const TestApiSocketPairs &other) = delete;
    TestApiSocketPairs(TestApiSocketPairs &&other) noexcept = delete;
    TestApiSocketPairs &operator=(TestApiSocketPairs &&other) noexcept = delete;
};
