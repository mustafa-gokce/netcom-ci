#include <catch2/catch_all.hpp>

#include <zmq.h>

class TestTransportVm
{
public:
    /*
     * Transports of virtual machines test fixture.
     */
    TestTransportVm() = default;
    ~TestTransportVm() = default;

    // delete copy and move operators
    TestTransportVm(const TestTransportVm &other) = delete;
    TestTransportVm &operator=(const TestTransportVm &other) = delete;
    TestTransportVm(TestTransportVm &&other) noexcept = delete;
    TestTransportVm &operator=(TestTransportVm &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestTransportVm,
                 "Linked libzmq has the VMCI transport in the VMCI test build",
                 "[TransportVm][testCapability]")
{
    // check the transport of the build
    REQUIRE(zmq_has("vmci") == NETCOM_TEST_EXPECTED_VMCI);
}
