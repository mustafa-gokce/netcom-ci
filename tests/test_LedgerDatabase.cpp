#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/LedgerDatabase.h"

using namespace netcom;

class TestLedgerDatabase
{
public:
    /*
     * Ledger database test fixture.
     */
    TestLedgerDatabase()
        : databasePath("netcom_test_ledger_database.db")
        , backupPath("netcom_test_ledger_database_backup.db")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestLedgerDatabase()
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
        const std::vector<std::string> paths({this->databasePath,
                                              this->databasePath + "-wal",
                                              this->databasePath + "-shm",
                                              this->backupPath,
                                              this->backupPath + "-wal",
                                              this->backupPath + "-shm"});
        std::for_each(paths.cbegin(), paths.cend(), [](const std::string &path) {
            [[maybe_unused]] const int result = std::remove(path.c_str());
        });
    }

    // delete copy and move operators
    TestLedgerDatabase(const TestLedgerDatabase &other) = delete;
    TestLedgerDatabase &operator=(const TestLedgerDatabase &other) = delete;
    TestLedgerDatabase(TestLedgerDatabase &&other) noexcept = delete;
    TestLedgerDatabase &operator=(TestLedgerDatabase &&other) noexcept = delete;

protected:
    const std::string databasePath; // database file of a test
    const std::string backupPath;   // backup file of a test
};

TEST_CASE_METHOD(TestLedgerDatabase,
                 "Ledger database tests are written",
                 "[LedgerDatabase][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of LedgerDatabase are not written yet");
}
