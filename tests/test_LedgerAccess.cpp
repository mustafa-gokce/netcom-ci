#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/LedgerAccess.h"

using namespace netcom;

class TestLedgerAccess
{
public:
    /*
     * Ledger access test fixture.
     */
    TestLedgerAccess()
        : accessListPath("netcom_test_ledger_access.access")
        , sessionKeyPath("netcom_test_ledger_access.secret")
    {
        // start without files of an earlier run
        this->removeFiles();
    }
    ~TestLedgerAccess()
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
        const std::vector<std::string> paths({this->accessListPath, this->sessionKeyPath});
        std::for_each(paths.cbegin(), paths.cend(), [](const std::string &path) {
            [[maybe_unused]] const int result = std::remove(path.c_str());
        });
    }

    // delete copy and move operators
    TestLedgerAccess(const TestLedgerAccess &other) = delete;
    TestLedgerAccess &operator=(const TestLedgerAccess &other) = delete;
    TestLedgerAccess(TestLedgerAccess &&other) noexcept = delete;
    TestLedgerAccess &operator=(TestLedgerAccess &&other) noexcept = delete;

protected:
    const std::string accessListPath; // allow-list of a test
    const std::string sessionKeyPath; // session key file of a test
};

TEST_CASE_METHOD(TestLedgerAccess, "Ledger access tests are written", "[LedgerAccess][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of LedgerAccess are not written yet");
}
