#include <string>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/AccountBook.h"

using namespace netcom;

class TestAccountBook
{
public:
    /*
     * Account book test fixture.
     */
    TestAccountBook() = default;
    ~TestAccountBook() = default;

    // delete copy and move operators
    TestAccountBook(const TestAccountBook &other) = delete;
    TestAccountBook &operator=(const TestAccountBook &other) = delete;
    TestAccountBook(TestAccountBook &&other) noexcept = delete;
    TestAccountBook &operator=(TestAccountBook &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestAccountBook, "Account book tests are written", "[AccountBook][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of AccountBook are not written yet");
}
