#include "../include/SnapshotBuilder.h"

namespace netcom::SnapshotBuilder {

std::vector<ArenaMessages::EntityChange> getEntityChanges(
    [[maybe_unused]] const std::vector<ArenaMessages::EntityState> &baseStates,
    [[maybe_unused]] const std::vector<ArenaMessages::EntityState> &entityStates)
{
    // NETCOM_STUB
    return std::vector<ArenaMessages::EntityChange>();
}

bool applyEntityChanges(
    [[maybe_unused]] const std::vector<ArenaMessages::EntityState> &baseStates,
    [[maybe_unused]] const std::vector<ArenaMessages::EntityChange> &entityChanges,
    [[maybe_unused]] std::vector<ArenaMessages::EntityState> &entityStates)
{
    // NETCOM_STUB
    return false;
}

SnapshotBuilder::SnapshotBuilder(const ArenaDefinitions::ChannelType channelType,
                                 const uint32_t keyframeInterval)
    : channelType(channelType)
    , keyframeInterval(keyframeInterval)
    , keyframeStates()
    , keyframeTick(0)
    , lastTick(0)
    , keyframeRequested(false)
    , keyframeCount(0)
    , deltaCount(0)
    , byteCount(0)
{
    // NETCOM_STUB
}

bool SnapshotBuilder::getSnapshot(
    [[maybe_unused]] const uint64_t tick,
    [[maybe_unused]] const uint64_t acknowledgedSequence,
    [[maybe_unused]] const std::vector<ArenaMessages::EntityState> &entityStates,
    [[maybe_unused]] Snapshot &snapshot)
{
    // NETCOM_STUB
    return false;
}

void SnapshotBuilder::requestKeyframe()
{
    // NETCOM_STUB
}

ArenaDefinitions::ChannelType SnapshotBuilder::getChannelType() const
{
    // NETCOM_STUB
    return ArenaDefinitions::ChannelType::UNKNOWN;
}

uint64_t SnapshotBuilder::getKeyframeTick() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t SnapshotBuilder::getKeyframeCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t SnapshotBuilder::getDeltaCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t SnapshotBuilder::getByteCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::SnapshotBuilder
