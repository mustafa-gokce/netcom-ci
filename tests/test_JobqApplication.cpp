#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/JobqApplication.h"

using namespace netcom;

class TestJobqApplication
{
public:
    /*
     * Jobq application test fixture.
     */
    TestJobqApplication()
    {
        // NETCOM_STUB
    }
    ~TestJobqApplication() = default;

    // delete copy and move operators
    TestJobqApplication(const TestJobqApplication &other) = delete;
    TestJobqApplication &operator=(const TestJobqApplication &other) = delete;
    TestJobqApplication(TestJobqApplication &&other) noexcept = delete;
    TestJobqApplication &operator=(TestJobqApplication &&other) noexcept = delete;
};
