#include <catch2/catch_all.hpp>

#include <zmq.h>

class TestDraftSecureWebSocket
{
public:
    /*
     * Secure WebSocket transport test fixture.
     */
    TestDraftSecureWebSocket() = default;
    ~TestDraftSecureWebSocket() = default;

    // delete copy and move operators
    TestDraftSecureWebSocket(const TestDraftSecureWebSocket &other) = delete;
    TestDraftSecureWebSocket &operator=(const TestDraftSecureWebSocket &other) = delete;
    TestDraftSecureWebSocket(TestDraftSecureWebSocket &&other) noexcept = delete;
    TestDraftSecureWebSocket &operator=(TestDraftSecureWebSocket &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestDraftSecureWebSocket,
                 "Linked libzmq has the secure WebSocket transport when GnuTLS is found",
                 "[DraftSecureWebSocket][testCapability]")
{
    // check the transport of the build, libzmq builds it only with GnuTLS
    REQUIRE(zmq_has("WSS") == NETCOM_TEST_EXPECTED_WSS);
}
