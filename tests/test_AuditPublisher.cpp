#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/AuditPublisher.h"
#include "../tests/TestSupport.h"

using namespace netcom;

class TestAuditPublisher
{
public:
    /*
     * Audit publisher test fixture.
     */
    TestAuditPublisher()
        : databasePath("netcom_test_audit_publisher.db")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestAuditPublisher()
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
    TestAuditPublisher(const TestAuditPublisher &other) = delete;
    TestAuditPublisher &operator=(const TestAuditPublisher &other) = delete;
    TestAuditPublisher(TestAuditPublisher &&other) noexcept = delete;
    TestAuditPublisher &operator=(TestAuditPublisher &&other) noexcept = delete;

protected:
    const std::string databasePath; // database file of a test
};

TEST_CASE_METHOD(TestAuditPublisher,
                 "Audit publisher tests are written",
                 "[AuditPublisher][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of AuditPublisher are not written yet");
}
