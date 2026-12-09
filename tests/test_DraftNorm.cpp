#include <catch2/catch_all.hpp>

#include <zmq.h>

class TestDraftNorm
{
public:
    /*
     * NORM transport test fixture.
     */
    TestDraftNorm() = default;
    ~TestDraftNorm() = default;

    // delete copy and move operators
    TestDraftNorm(const TestDraftNorm &other) = delete;
    TestDraftNorm &operator=(const TestDraftNorm &other) = delete;
    TestDraftNorm(TestDraftNorm &&other) noexcept = delete;
    TestDraftNorm &operator=(TestDraftNorm &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestDraftNorm,
                 "Linked libzmq has the NORM transport in the NORM test build",
                 "[DraftNorm][testCapability]")
{
    // check the transport of the build
    REQUIRE(zmq_has("norm") == NETCOM_TEST_EXPECTED_NORM);
}
