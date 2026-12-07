#include <zmq.h>

#include <catch2/catch_all.hpp>

class TestApiUtilities
{
public:
    /*
     * ZeroMQ utility API test fixture.
     */
    TestApiUtilities()
    {
        // NETCOM_STUB
    }
    ~TestApiUtilities() = default;

    // delete copy and move operators
    TestApiUtilities(const TestApiUtilities &other) = delete;
    TestApiUtilities &operator=(const TestApiUtilities &other) = delete;
    TestApiUtilities(TestApiUtilities &&other) noexcept = delete;
    TestApiUtilities &operator=(TestApiUtilities &&other) noexcept = delete;
};
