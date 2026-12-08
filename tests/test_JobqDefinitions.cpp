#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/JobqDefinitions.h"

using namespace netcom;

class TestJobqDefinitions
{
public:
    /*
     * Jobq definitions test fixture.
     */
    TestJobqDefinitions()
    {
        // NETCOM_STUB
    }
    ~TestJobqDefinitions() = default;

    // delete copy and move operators
    TestJobqDefinitions(const TestJobqDefinitions &other) = delete;
    TestJobqDefinitions &operator=(const TestJobqDefinitions &other) = delete;
    TestJobqDefinitions(TestJobqDefinitions &&other) noexcept = delete;
    TestJobqDefinitions &operator=(TestJobqDefinitions &&other) noexcept = delete;
};
