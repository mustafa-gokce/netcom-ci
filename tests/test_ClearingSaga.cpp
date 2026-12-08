#include <string>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/ClearingSaga.h"

using namespace netcom;

class TestClearingSaga
{
public:
    /*
     * Clearing saga test fixture.
     */
    TestClearingSaga() = default;
    ~TestClearingSaga() = default;

    // delete copy and move operators
    TestClearingSaga(const TestClearingSaga &other) = delete;
    TestClearingSaga &operator=(const TestClearingSaga &other) = delete;
    TestClearingSaga(TestClearingSaga &&other) noexcept = delete;
    TestClearingSaga &operator=(TestClearingSaga &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestClearingSaga, "Clearing saga tests are written", "[ClearingSaga][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of ClearingSaga are not written yet");
}
