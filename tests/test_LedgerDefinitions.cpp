#include <string>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/LedgerDefinitions.h"
#include "../apps/ledger/include/LedgerSettings.h"

using namespace netcom;

class TestLedgerDefinitions
{
public:
    /*
     * Ledger definitions test fixture.
     */
    TestLedgerDefinitions() = default;
    ~TestLedgerDefinitions() = default;

    // delete copy and move operators
    TestLedgerDefinitions(const TestLedgerDefinitions &other) = delete;
    TestLedgerDefinitions &operator=(const TestLedgerDefinitions &other) = delete;
    TestLedgerDefinitions(TestLedgerDefinitions &&other) noexcept = delete;
    TestLedgerDefinitions &operator=(TestLedgerDefinitions &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestLedgerDefinitions,
                 "Ledger definitions tests are written",
                 "[LedgerDefinitions][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of LedgerDefinitions are not written yet");
}
