#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiPipeline
{
public:
    /*
     * ZeroMQ pipeline API test fixture.
     */
    TestApiPipeline()
    {
        // NETCOM_STUB
    }
    ~TestApiPipeline() = default;

    // delete copy and move operators
    TestApiPipeline(const TestApiPipeline &other) = delete;
    TestApiPipeline &operator=(const TestApiPipeline &other) = delete;
    TestApiPipeline(TestApiPipeline &&other) noexcept = delete;
    TestApiPipeline &operator=(TestApiPipeline &&other) noexcept = delete;
};
