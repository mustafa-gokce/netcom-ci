#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/IdempotencyTable.h"
#include "../tests/MockClock.h"

using namespace netcom;

class TestIdempotencyTable
{
public:
    /*
     * Idempotency table test fixture.
     */
    TestIdempotencyTable()
        : databasePath("netcom_test_idempotency_table.db")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestIdempotencyTable()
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
    TestIdempotencyTable(const TestIdempotencyTable &other) = delete;
    TestIdempotencyTable &operator=(const TestIdempotencyTable &other) = delete;
    TestIdempotencyTable(TestIdempotencyTable &&other) noexcept = delete;
    TestIdempotencyTable &operator=(TestIdempotencyTable &&other) noexcept = delete;

protected:
    const std::string databasePath; // database file of a test
};

TEST_CASE_METHOD(TestIdempotencyTable,
                 "Idempotency table tests are written",
                 "[IdempotencyTable][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of IdempotencyTable are not written yet");
}
