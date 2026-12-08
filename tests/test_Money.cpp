#include <string>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/Money.h"

using namespace netcom;

class TestMoney
{
public:
    /*
     * Money test fixture.
     */
    TestMoney() = default;
    ~TestMoney() = default;

    // delete copy and move operators
    TestMoney(const TestMoney &other) = delete;
    TestMoney &operator=(const TestMoney &other) = delete;
    TestMoney(TestMoney &&other) noexcept = delete;
    TestMoney &operator=(TestMoney &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestMoney, "Money tests are written", "[Money][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of Money are not written yet");
}
