#include "../include/ShardMap.h"

namespace netcom::ShardMap {

ShardMap::ShardMap(const uint32_t seed, const size_t virtualNodeCount)
    : seed(seed)
    , virtualNodeCount(virtualNodeCount)
    , ring()
    , shardCount(0)
{
    // NETCOM_STUB
}

ShardMap::~ShardMap()
{
    // NETCOM_STUB
}

bool ShardMap::addShard([[maybe_unused]] const std::string &shardName)
{
    // NETCOM_STUB
    return false;
}

bool ShardMap::removeShard([[maybe_unused]] const std::string &shardName)
{
    // NETCOM_STUB
    return false;
}

bool ShardMap::getShard([[maybe_unused]] const std::string_view key,
                        [[maybe_unused]] std::string &shardName) const
{
    // NETCOM_STUB
    return false;
}

size_t ShardMap::getShardCount() const
{
    // NETCOM_STUB
    return 0;
}

size_t ShardMap::getVirtualNodeCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::ShardMap
