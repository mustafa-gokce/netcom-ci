#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/LedgerClient.h"
#include "../apps/ledger/include/LedgerServer.h"
#include "../tests/TestSupport.h"

using namespace netcom;

class TestLedgerClient
{
public:
    /*
     * Ledger client test fixture.
     */
    TestLedgerClient()
        : databasePath("netcom_test_ledger_client.db")
        , otherDatabasePath("netcom_test_ledger_client_other.db")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestLedgerClient()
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
                                              this->otherDatabasePath + "-shm"});
        std::for_each(paths.cbegin(), paths.cend(), [](const std::string &path) {
            [[maybe_unused]] const int result = std::remove(path.c_str());
        });
    }

    // delete copy and move operators
    TestLedgerClient(const TestLedgerClient &other) = delete;
    TestLedgerClient &operator=(const TestLedgerClient &other) = delete;
    TestLedgerClient(TestLedgerClient &&other) noexcept = delete;
    TestLedgerClient &operator=(TestLedgerClient &&other) noexcept = delete;

protected:
    const std::string databasePath;      // database file of shard 0
    const std::string otherDatabasePath; // database file of shard 1
};

TEST_CASE_METHOD(TestLedgerClient, "Ledger client tests are written", "[LedgerClient][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of LedgerClient are not written yet");
}
