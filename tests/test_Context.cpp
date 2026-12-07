#include <catch2/catch_all.hpp>

#include "../transport/include/Context.h"

using namespace netcom;

class TestContext
{
public:
    /*
     * Context test fixture.
     */
    TestContext()
    {
        // NETCOM_STUB
    }
    ~TestContext() = default;

    // delete copy and move operators
    TestContext(const TestContext &other) = delete;
    TestContext &operator=(const TestContext &other) = delete;
    TestContext(TestContext &&other) noexcept = delete;
    TestContext &operator=(TestContext &&other) noexcept = delete;
};
