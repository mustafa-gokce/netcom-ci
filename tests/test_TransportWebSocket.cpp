#include <catch2/catch_all.hpp>

#include <zmq.h>

class TestTransportWebSocket
{
public:
    /*
     * WebSocket transport test fixture.
     */
    TestTransportWebSocket() = default;
    ~TestTransportWebSocket() = default;

    // delete copy and move operators
    TestTransportWebSocket(const TestTransportWebSocket &other) = delete;
    TestTransportWebSocket &operator=(const TestTransportWebSocket &other) = delete;
    TestTransportWebSocket(TestTransportWebSocket &&other) noexcept = delete;
    TestTransportWebSocket &operator=(TestTransportWebSocket &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestTransportWebSocket,
                 "Linked libzmq has the WebSocket transport in the WebSocket test build",
                 "[TransportWebSocket][testCapability]")
{
    // check the transport of the build, libzmq names it in upper case
    REQUIRE(zmq_has("WS") == NETCOM_TEST_EXPECTED_WS);
}
