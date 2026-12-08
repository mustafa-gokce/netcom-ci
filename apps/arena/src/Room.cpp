#include "../include/Room.h"

#include "../include/ArenaSettings.h"

namespace netcom::Room {

Room::Room(const uint32_t roomId, const uint64_t seed, const size_t capacity)
    : roomId(roomId)
    , capacity(capacity)
    , world(seed)
    , interestFilter(this->world, ArenaSettings::VIEW_RADIUS)
    , roomSnapshotBuilder(ArenaDefinitions::ChannelType::ROOM,
                          ArenaSettings::KEYFRAME_INTERVAL_TICKS)
    , spectatorSnapshotBuilder(ArenaDefinitions::ChannelType::SPECTATOR,
                               ArenaSettings::SPECTATOR_INTERVAL_TICKS)
    , roomPlayers()
    , inputQueues()
    , playerSnapshotBuilders()
    , delayedStates()
    , replayRecorder(nullptr)
    , watched(false)
    , rosterChanged(false)
{
    // NETCOM_STUB
}

Room::~Room()
{
    // NETCOM_STUB
}

bool Room::startRecording([[maybe_unused]] const std::string &directory,
                          [[maybe_unused]] const std::chrono::milliseconds tickPeriod,
                          [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return false;
}

ArenaDefinitions::ArenaStatusType Room::addPlayer(
    [[maybe_unused]] const std::string &name,
    [[maybe_unused]] const std::chrono::milliseconds wallTime,
    [[maybe_unused]] uint16_t &entityId)
{
    // NETCOM_STUB
    return ArenaDefinitions::ArenaStatusType::UNKNOWN;
}

bool Room::removePlayer([[maybe_unused]] const uint16_t entityId,
                        [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return false;
}

void Room::setConnected([[maybe_unused]] const uint16_t entityId,
                        [[maybe_unused]] const bool connected)
{
    // NETCOM_STUB
}

ArenaDefinitions::InputVerdictType Room::addInput(
    [[maybe_unused]] const uint16_t entityId,
    [[maybe_unused]] const ArenaMessages::InputMessage &inputMessage)
{
    // NETCOM_STUB
    return ArenaDefinitions::InputVerdictType::UNKNOWN;
}

void Room::requestKeyframe([[maybe_unused]] const uint16_t entityId,
                           [[maybe_unused]] const ArenaDefinitions::ChannelType channelType)
{
    // NETCOM_STUB
}

void Room::setWatched([[maybe_unused]] const bool watched)
{
    // NETCOM_STUB
}

void Room::step([[maybe_unused]] const std::chrono::milliseconds wallTime,
                [[maybe_unused]] std::vector<RoomPacket> &roomPackets)
{
    // NETCOM_STUB
}

void Room::close([[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
}

uint32_t Room::getRoomId() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Room::getSeed() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Room::getTick() const
{
    // NETCOM_STUB
    return 0;
}

size_t Room::getCapacity() const
{
    // NETCOM_STUB
    return 0;
}

size_t Room::getPlayerCount() const
{
    // NETCOM_STUB
    return 0;
}

std::vector<RoomPlayer> Room::getRoomPlayers() const
{
    // NETCOM_STUB
    return std::vector<RoomPlayer>();
}

bool Room::getRoomPlayer([[maybe_unused]] const uint16_t entityId,
                         [[maybe_unused]] RoomPlayer &roomPlayer) const
{
    // NETCOM_STUB
    return false;
}

uint32_t Room::getChecksum() const
{
    // NETCOM_STUB
    return 0;
}

const World::World &Room::getWorld() const
{
    // NETCOM_STUB
    return this->world;
}

bool Room::getWatched() const
{
    // NETCOM_STUB
    return false;
}

std::string Room::getReplayPath() const
{
    // NETCOM_STUB
    return std::string();
}

} // namespace netcom::Room
