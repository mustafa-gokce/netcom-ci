#include <catch2/catch_all.hpp>

#include "../security/include/TokenAuthority.h"

using namespace netcom;

class TestTokenAuthority
{
public:
    /*
     * Token authority test fixture.
     */
    TestTokenAuthority()
    {
        // NETCOM_STUB
    }
    ~TestTokenAuthority() = default;

    // delete copy and move operators
    TestTokenAuthority(const TestTokenAuthority &other) = delete;
    TestTokenAuthority &operator=(const TestTokenAuthority &other) = delete;
    TestTokenAuthority(TestTokenAuthority &&other) noexcept = delete;
    TestTokenAuthority &operator=(TestTokenAuthority &&other) noexcept = delete;
};
