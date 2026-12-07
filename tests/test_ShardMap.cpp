#include <catch2/catch_all.hpp>

#include "../patterns/include/ShardMap.h"

using namespace netcom;

class TestShardMap
{
public:
    /*
     * Shard map test fixture.
     */
    TestShardMap()
    {
        // NETCOM_STUB
    }
    ~TestShardMap() = default;

    // delete copy and move operators
    TestShardMap(const TestShardMap &other) = delete;
    TestShardMap &operator=(const TestShardMap &other) = delete;
    TestShardMap(TestShardMap &&other) noexcept = delete;
    TestShardMap &operator=(TestShardMap &&other) noexcept = delete;
};
