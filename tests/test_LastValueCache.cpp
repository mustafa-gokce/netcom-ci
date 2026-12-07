#include <catch2/catch_all.hpp>

#include "../patterns/include/LastValueCache.h"

using namespace netcom;

class TestLastValueCache
{
public:
    /*
     * Last value cache test fixture.
     */
    TestLastValueCache()
    {
        // NETCOM_STUB
    }
    ~TestLastValueCache() = default;

    // delete copy and move operators
    TestLastValueCache(const TestLastValueCache &other) = delete;
    TestLastValueCache &operator=(const TestLastValueCache &other) = delete;
    TestLastValueCache(TestLastValueCache &&other) noexcept = delete;
    TestLastValueCache &operator=(TestLastValueCache &&other) noexcept = delete;
};
