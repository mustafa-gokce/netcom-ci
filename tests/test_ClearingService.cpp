#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/ClearingService.h"
#include "../apps/ledger/include/LedgerServer.h"
#include "../tests/TestSupport.h"

using namespace netcom;

class TestClearingService
{
public:
    /*
     * Clearing service test fixture.
     */
    TestClearingService()
        : databasePath("netcom_test_clearing_service.db")
        , otherDatabasePath("netcom_test_clearing_service_other.db")
        , journalPath("netcom_test_clearing_service.journal")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestClearingService()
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
                                              this->otherDatabasePath,
                                              this->otherDatabasePath + "-wal",
                                              this->otherDatabasePath + "-shm",
                                              this->journalPath});
        std::for_each(paths.cbegin(), paths.cend(), [](const std::string &path) {
            [[maybe_unused]] const int result = std::remove(path.c_str());
        });
    }

    // delete copy and move operators
    TestClearingService(const TestClearingService &other) = delete;
    TestClearingService &operator=(const TestClearingService &other) = delete;
    TestClearingService(TestClearingService &&other) noexcept = delete;
    TestClearingService &operator=(TestClearingService &&other) noexcept = delete;

protected:
    const std::string databasePath;      // database file of shard 0
    const std::string otherDatabasePath; // database file of shard 1
    const std::string journalPath;       // saga log of a test
};

TEST_CASE_METHOD(TestClearingService,
                 "Clearing service tests are written",
                 "[ClearingService][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of ClearingService are not written yet");
}
