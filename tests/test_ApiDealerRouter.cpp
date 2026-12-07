#include <zmq.hpp>
#include <zmq_addon.hpp>

#include <catch2/catch_all.hpp>

class TestApiDealerRouter
{
public:
    /*
     * ZeroMQ dealer and router API test fixture.
     */
    TestApiDealerRouter()
    {
        // NETCOM_STUB
    }
    ~TestApiDealerRouter() = default;

    // delete copy and move operators
    TestApiDealerRouter(const TestApiDealerRouter &other) = delete;
    TestApiDealerRouter &operator=(const TestApiDealerRouter &other) = delete;
    TestApiDealerRouter(TestApiDealerRouter &&other) noexcept = delete;
    TestApiDealerRouter &operator=(TestApiDealerRouter &&other) noexcept = delete;
};
