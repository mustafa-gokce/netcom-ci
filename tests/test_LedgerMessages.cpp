#include <string>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/LedgerMessages.h"

using namespace netcom;

class TestLedgerMessages
{
public:
    /*
     * Ledger messages test fixture.
     */
    TestLedgerMessages() = default;
    ~TestLedgerMessages() = default;

    // delete copy and move operators
    TestLedgerMessages(const TestLedgerMessages &other) = delete;
    TestLedgerMessages &operator=(const TestLedgerMessages &other) = delete;
    TestLedgerMessages(TestLedgerMessages &&other) noexcept = delete;
    TestLedgerMessages &operator=(TestLedgerMessages &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestLedgerMessages,
                 "Ledger messages tests are written",
                 "[LedgerMessages][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of LedgerMessages are not written yet");
}
