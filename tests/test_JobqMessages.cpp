#include <catch2/catch_all.hpp>

#include "../apps/jobq/include/JobqMessages.h"

using namespace netcom;

class TestJobqMessages
{
public:
    /*
     * Jobq messages test fixture.
     */
    TestJobqMessages()
    {
        // NETCOM_STUB
    }
    ~TestJobqMessages() = default;

    // delete copy and move operators
    TestJobqMessages(const TestJobqMessages &other) = delete;
    TestJobqMessages &operator=(const TestJobqMessages &other) = delete;
    TestJobqMessages(TestJobqMessages &&other) noexcept = delete;
    TestJobqMessages &operator=(TestJobqMessages &&other) noexcept = delete;
};
