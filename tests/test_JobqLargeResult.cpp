#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/JobClient.h"

using namespace netcom;

class TestJobqLargeResult
{
public:
    /*
     * Jobq large result test fixture.
     */
    TestJobqLargeResult()
    {
        // NETCOM_STUB
    }
    ~TestJobqLargeResult() = default;

    // delete copy and move operators
    TestJobqLargeResult(const TestJobqLargeResult &other) = delete;
    TestJobqLargeResult &operator=(const TestJobqLargeResult &other) = delete;
    TestJobqLargeResult(TestJobqLargeResult &&other) noexcept = delete;
    TestJobqLargeResult &operator=(TestJobqLargeResult &&other) noexcept = delete;
};
