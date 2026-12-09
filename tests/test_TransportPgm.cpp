#include <catch2/catch_all.hpp>

#include <zmq.h>

class TestTransportPgm
{
public:
    /*
     * PGM transport test fixture.
     */
    TestTransportPgm() = default;
    ~TestTransportPgm() = default;

    // delete copy and move operators
    TestTransportPgm(const TestTransportPgm &other) = delete;
    TestTransportPgm &operator=(const TestTransportPgm &other) = delete;
    TestTransportPgm(TestTransportPgm &&other) noexcept = delete;
    TestTransportPgm &operator=(TestTransportPgm &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestTransportPgm,
                 "Linked libzmq has the PGM transports in the PGM test build",
                 "[TransportPgm][testCapability]")
{
    // check the transport of the build, pgm stands for pgm and epgm
    REQUIRE(zmq_has("pgm") == NETCOM_TEST_EXPECTED_PGM);
}
