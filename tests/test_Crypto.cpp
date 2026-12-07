#include <catch2/catch_all.hpp>

#include "../security/include/Crypto.h"

using namespace netcom;

class TestCrypto
{
public:
    /*
     * Crypto test fixture.
     */
    TestCrypto()
    {
        // NETCOM_STUB
    }
    ~TestCrypto() = default;

    // delete copy and move operators
    TestCrypto(const TestCrypto &other) = delete;
    TestCrypto &operator=(const TestCrypto &other) = delete;
    TestCrypto(TestCrypto &&other) noexcept = delete;
    TestCrypto &operator=(TestCrypto &&other) noexcept = delete;
};
