#include <string>

#include <catch2/catch_all.hpp>

#include "../apps/ledger/include/ResponseCollector.h"

using namespace netcom;

class TestResponseCollector
{
public:
    /*
     * Response collector test fixture.
     */
    TestResponseCollector() = default;
    ~TestResponseCollector() = default;

    // delete copy and move operators
    TestResponseCollector(const TestResponseCollector &other) = delete;
    TestResponseCollector &operator=(const TestResponseCollector &other) = delete;
    TestResponseCollector(TestResponseCollector &&other) noexcept = delete;
    TestResponseCollector &operator=(TestResponseCollector &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestResponseCollector,
                 "Response collector tests are written",
                 "[ResponseCollector][testStub]")
{
    // NETCOM_STUB
    SKIP("The tests of ResponseCollector are not written yet");
}
