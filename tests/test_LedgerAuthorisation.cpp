#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/LedgerWorker.h"
#include "../apps/ledger/include/SessionTable.h"
#include "../tests/MockClock.h"

using namespace netcom;

class TestLedgerAuthorisation
{
public:
    /*
     * Ledger authorisation test fixture.
     */
    TestLedgerAuthorisation()
        : databasePath("netcom_test_ledger_authorisation.db")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestLedgerAuthorisation()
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
    TestLedgerAuthorisation(const TestLedgerAuthorisation &other) = delete;
    TestLedgerAuthorisation &operator=(const TestLedgerAuthorisation &other) = delete;
    TestLedgerAuthorisation(TestLedgerAuthorisation &&other) noexcept = delete;
    TestLedgerAuthorisation &operator=(TestLedgerAuthorisation &&other) noexcept = delete;

protected:
    const std::string databasePath; // database file of a test
};

TEST_CASE_METHOD(TestLedgerAuthorisation,
                 "Ledger authorisation tests are written",
                 "[LedgerAuthorisation][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of LedgerAuthorisation are not written yet");
}
