#include <zmq.hpp>

#include <catch2/catch_all.hpp>

class TestApiCurve
{
public:
    /*
     * ZeroMQ CURVE API test fixture.
     */
    TestApiCurve()
    {
        // NETCOM_STUB
    }
    ~TestApiCurve() = default;

    // delete copy and move operators
    TestApiCurve(const TestApiCurve &other) = delete;
    TestApiCurve &operator=(const TestApiCurve &other) = delete;
    TestApiCurve(TestApiCurve &&other) noexcept = delete;
    TestApiCurve &operator=(TestApiCurve &&other) noexcept = delete;
};
