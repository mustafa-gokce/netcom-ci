#include <string>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/AuditChain.h"

using namespace netcom;

class TestAuditChain
{
public:
    /*
     * Audit chain test fixture.
     */
    TestAuditChain() = default;
    ~TestAuditChain() = default;

    // delete copy and move operators
    TestAuditChain(const TestAuditChain &other) = delete;
    TestAuditChain &operator=(const TestAuditChain &other) = delete;
    TestAuditChain(TestAuditChain &&other) noexcept = delete;
    TestAuditChain &operator=(TestAuditChain &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestAuditChain, "Audit chain tests are written", "[AuditChain][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of AuditChain are not written yet");
}
