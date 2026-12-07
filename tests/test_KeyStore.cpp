#include <catch2/catch_all.hpp>

#include "../security/include/KeyStore.h"

using namespace netcom;

class TestKeyStore
{
public:
    /*
     * Key store test fixture.
     */
    TestKeyStore()
    {
        // NETCOM_STUB
    }
    ~TestKeyStore() = default;

    // delete copy and move operators
    TestKeyStore(const TestKeyStore &other) = delete;
    TestKeyStore &operator=(const TestKeyStore &other) = delete;
    TestKeyStore(TestKeyStore &&other) noexcept = delete;
    TestKeyStore &operator=(TestKeyStore &&other) noexcept = delete;
};
