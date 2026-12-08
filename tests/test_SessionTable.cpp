#include <string>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/SessionTable.h"
#include "../tests/MockClock.h"

using namespace netcom;

class TestSessionTable
{
public:
    /*
     * Session table test fixture.
     */
    TestSessionTable() = default;
    ~TestSessionTable() = default;

    // delete copy and move operators
    TestSessionTable(const TestSessionTable &other) = delete;
    TestSessionTable &operator=(const TestSessionTable &other) = delete;
    TestSessionTable(TestSessionTable &&other) noexcept = delete;
    TestSessionTable &operator=(TestSessionTable &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestSessionTable, "Session table tests are written", "[SessionTable][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of SessionTable are not written yet");
}
