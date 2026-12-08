#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/AuditFollower.h"
#include "../apps/ledger/include/LedgerServer.h"
#include "../tests/TestSupport.h"

using namespace netcom;

class TestAuditFollower
{
public:
    /*
     * Audit follower test fixture.
     */
    TestAuditFollower()
        : databasePath("netcom_test_audit_follower.db")
        , storePath("netcom_test_audit_follower.journal")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestAuditFollower()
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
                                              this->storePath});
        std::for_each(paths.cbegin(), paths.cend(), [](const std::string &path) {
            [[maybe_unused]] const int result = std::remove(path.c_str());
        });
    }

    // delete copy and move operators
    TestAuditFollower(const TestAuditFollower &other) = delete;
    TestAuditFollower &operator=(const TestAuditFollower &other) = delete;
    TestAuditFollower(TestAuditFollower &&other) noexcept = delete;
    TestAuditFollower &operator=(TestAuditFollower &&other) noexcept = delete;

protected:
    const std::string databasePath; // database file of a test
    const std::string storePath;    // audit store of a test
};

TEST_CASE_METHOD(TestAuditFollower, "Audit follower tests are written", "[AuditFollower][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of AuditFollower are not written yet");
}
