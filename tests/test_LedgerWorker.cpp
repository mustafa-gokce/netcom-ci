#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/LedgerWorker.h"
#include "../tests/MockClock.h"

using namespace netcom;

class TestLedgerWorker
{
public:
    /*
     * Ledger worker test fixture.
     */
    TestLedgerWorker()
        : databasePath("netcom_test_ledger_worker.db")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestLedgerWorker()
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
    TestLedgerWorker(const TestLedgerWorker &other) = delete;
    TestLedgerWorker &operator=(const TestLedgerWorker &other) = delete;
    TestLedgerWorker(TestLedgerWorker &&other) noexcept = delete;
    TestLedgerWorker &operator=(TestLedgerWorker &&other) noexcept = delete;

protected:
    const std::string databasePath; // database file of a test
};

TEST_CASE_METHOD(TestLedgerWorker, "Ledger worker tests are written", "[LedgerWorker][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of LedgerWorker are not written yet");
}
