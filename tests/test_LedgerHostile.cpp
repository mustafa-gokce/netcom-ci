#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/LedgerServer.h"
#include "../tests/TestSupport.h"

using namespace netcom;

class TestLedgerHostile
{
public:
    /*
     * Ledger hostile test fixture.
     */
    TestLedgerHostile()
        : databasePath("netcom_test_ledger_hostile.db")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestLedgerHostile()
    {
        // remove the files of the test
        this->removeFiles();
    }

    /*
     * Remove the files of the fixture, with the WAL and shared memory files of the databases.
     */
    void removeFiles() const
    {
        // a file that does not exist is not an error here
        const std::vector<std::string> paths(
            {this->databasePath, this->databasePath + "-wal", this->databasePath + "-shm"});
        std::for_each(paths.cbegin(), paths.cend(), [](const std::string &path) {
            [[maybe_unused]] const int result = std::remove(path.c_str());
        });
    }

    // delete copy and move operators
    TestLedgerHostile(const TestLedgerHostile &other) = delete;
    TestLedgerHostile &operator=(const TestLedgerHostile &other) = delete;
    TestLedgerHostile(TestLedgerHostile &&other) noexcept = delete;
    TestLedgerHostile &operator=(TestLedgerHostile &&other) noexcept = delete;

protected:
    const std::string databasePath; // database file of a test
};

TEST_CASE_METHOD(TestLedgerHostile, "Ledger hostile tests are written", "[LedgerHostile][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of LedgerHostile are not written yet");
}
