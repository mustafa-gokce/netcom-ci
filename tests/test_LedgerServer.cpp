#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/LedgerServer.h"
#include "../tests/TestSupport.h"

using namespace netcom;

class TestLedgerServer
{
public:
    /*
     * Ledger server test fixture.
     */
    TestLedgerServer()
        : databasePath("netcom_test_ledger_server.db")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestLedgerServer()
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
    TestLedgerServer(const TestLedgerServer &other) = delete;
    TestLedgerServer &operator=(const TestLedgerServer &other) = delete;
    TestLedgerServer(TestLedgerServer &&other) noexcept = delete;
    TestLedgerServer &operator=(TestLedgerServer &&other) noexcept = delete;

protected:
    const std::string databasePath; // database file of a test
};

TEST_CASE_METHOD(TestLedgerServer, "Ledger server tests are written", "[LedgerServer][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of LedgerServer are not written yet");
}
