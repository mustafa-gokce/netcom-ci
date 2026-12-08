#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/JobTable.h"

using namespace netcom;

class TestJobTable
{
public:
    /*
     * Job table test fixture.
     */
    TestJobTable()
    {
        // NETCOM_STUB
    }
    ~TestJobTable() = default;

    // delete copy and move operators
    TestJobTable(const TestJobTable &other) = delete;
    TestJobTable &operator=(const TestJobTable &other) = delete;
    TestJobTable(TestJobTable &&other) noexcept = delete;
    TestJobTable &operator=(TestJobTable &&other) noexcept = delete;
};
