#ifndef NETCOM_SHARD_MAP_H
#define NETCOM_SHARD_MAP_H

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>

namespace netcom::ShardMap {

class ShardMap final
{
public:
    /*
     * Pure consistent-hash ring of shards with seeded virtual nodes (added in L067).
     * Adding or removing a shard moves only the keys of that shard, every other key keeps its shard.
     * The CRC32 of core places the nodes, so the ring is the same on every platform.
     */
    explicit ShardMap(uint32_t seed, size_t virtualNodeCount);
    ~ShardMap();

    // delete copy constructor and copy assignment operator
    ShardMap(const ShardMap &) = delete;
    ShardMap &operator=(const ShardMap &) = delete;

    // delete move constructor and move assignment operator
    ShardMap(ShardMap &&) = delete;
    ShardMap &operator=(ShardMap &&) = delete;

public:
    /*
     * Add a shard with its virtual nodes, get false for a shard that is known.
     */
    [[nodiscard]] bool addShard(const std::string &shardName);

    /*
     * Remove a shard with its virtual nodes, get false for an unknown shard.
     */
    [[nodiscard]] bool removeShard(const std::string &shardName);

    /*
     * Get the shard of a key, false when the ring is empty.
     */
    [[nodiscard]] bool getShard(std::string_view key, std::string &shardName) const;

public:
    /*
     * Get the number of shards.
     */
    [[nodiscard]] size_t getShardCount() const;

    /*
     * Get the number of virtual nodes of every shard.
     */
    [[nodiscard]] size_t getVirtualNodeCount() const;

private:
    const uint32_t seed;                  // seed of the node positions
    const size_t virtualNodeCount;        // virtual nodes of every shard
    std::map<uint32_t, std::string> ring; // shard name by node position
    size_t shardCount;                    // shards on the ring
};

} // namespace netcom::ShardMap

#endif // NETCOM_SHARD_MAP_H
