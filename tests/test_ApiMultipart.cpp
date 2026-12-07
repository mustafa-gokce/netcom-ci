#include <zmq.hpp>
#include <zmq_addon.hpp>

#include <catch2/catch_all.hpp>

class TestApiMultipart
{
public:
    /*
     * ZeroMQ multipart API test fixture.
     */
    TestApiMultipart()
    {
        // NETCOM_STUB
    }
    ~TestApiMultipart() = default;

    // delete copy and move operators
    TestApiMultipart(const TestApiMultipart &other) = delete;
    TestApiMultipart &operator=(const TestApiMultipart &other) = delete;
    TestApiMultipart(TestApiMultipart &&other) noexcept = delete;
    TestApiMultipart &operator=(TestApiMultipart &&other) noexcept = delete;
};
