#include <catch2/catch_all.hpp>

#include "../security/include/AccessPolicy.h"

using namespace netcom;

class TestAccessPolicy
{
public:
    /*
     * Access policy test fixture.
     */
    TestAccessPolicy()
    {
        // NETCOM_STUB
    }
    ~TestAccessPolicy() = default;

    // delete copy and move operators
    TestAccessPolicy(const TestAccessPolicy &other) = delete;
    TestAccessPolicy &operator=(const TestAccessPolicy &other) = delete;
    TestAccessPolicy(TestAccessPolicy &&other) noexcept = delete;
    TestAccessPolicy &operator=(TestAccessPolicy &&other) noexcept = delete;
};
