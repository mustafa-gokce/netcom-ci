#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/LedgerAdmin.h"
#include "../tests/MockClock.h"

using namespace netcom;

class TestLedgerAdmin
{
public:
    /*
     * Ledger admin test fixture.
     */
    TestLedgerAdmin()
        : databasePath("netcom_test_ledger_admin.db")
        , backupPath("netcom_test_ledger_admin_backup.db")
        , restorePath("netcom_test_ledger_admin_restore.db")
        , journalPath("netcom_test_ledger_admin.journal")
        , passwordPath("netcom_test_ledger_admin.password")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestLedgerAdmin()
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
                                              this->backupPath + "-shm",
                                              this->restorePath,
                                              this->restorePath + "-wal",
                                              this->restorePath + "-shm",
                                              this->journalPath,
                                              this->passwordPath});
        std::for_each(paths.cbegin(), paths.cend(), [](const std::string &path) {
            [[maybe_unused]] const int result = std::remove(path.c_str());
        });
    }

    // delete copy and move operators
    TestLedgerAdmin(const TestLedgerAdmin &other) = delete;
    TestLedgerAdmin &operator=(const TestLedgerAdmin &other) = delete;
    TestLedgerAdmin(TestLedgerAdmin &&other) noexcept = delete;
    TestLedgerAdmin &operator=(TestLedgerAdmin &&other) noexcept = delete;

protected:
    const std::string databasePath; // database file of a test
    const std::string backupPath;   // backup file of a test
    const std::string restorePath;  // restored database of a test
    const std::string journalPath;  // audit store of a test
    const std::string passwordPath; // password file of a test
};

TEST_CASE_METHOD(TestLedgerAdmin, "Ledger admin tests are written", "[LedgerAdmin][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of LedgerAdmin are not written yet");
}
