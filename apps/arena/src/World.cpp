#include "../include/World.h"

namespace netcom::World {

World::World(const uint64_t seed)
    : seed(seed)
    , tick(0)
    , random(static_cast<uint32_t>(seed))
    , walls()
    , entities()
    , releasedEntityIds()
{
    // NETCOM_STUB
}

uint16_t World::addPlayer()
{
    // NETCOM_STUB
    return 0;
}

bool World::removePlayer([[maybe_unused]] const uint16_t entityId)
{
    // NETCOM_STUB
    return false;
}

void World::step([[maybe_unused]] const std::vector<PlayerInput> &playerInputs)
{
    // NETCOM_STUB
}

Entity World::getMovedPlayer([[maybe_unused]] const Entity &entity,
                             [[maybe_unused]] const uint8_t inputFlags) const
{
    // NETCOM_STUB
    return Entity();
}

uint64_t World::getTick() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t World::getSeed() const
{
    // NETCOM_STUB
    return 0;
}

const std::map<uint16_t, Entity> &World::getEntities() const
{
    // NETCOM_STUB
    return this->entities;
}

bool World::getEntity([[maybe_unused]] const uint16_t entityId,
                      [[maybe_unused]] Entity &entity) const
{
    // NETCOM_STUB
    return false;
}

size_t World::getPlayerCount() const
{
    // NETCOM_STUB
    return 0;
}

bool World::getWall([[maybe_unused]] const int32_t column, [[maybe_unused]] const int32_t row) const
{
    // NETCOM_STUB
    return false;
}

bool World::getLineOfSight([[maybe_unused]] const int32_t fromX,
                           [[maybe_unused]] const int32_t fromY,
                           [[maybe_unused]] const int32_t toX,
                           [[maybe_unused]] const int32_t toY) const
{
    // NETCOM_STUB
    return false;
}

uint32_t World::getChecksum() const
{
    // NETCOM_STUB
    return 0;
}

std::vector<ArenaMessages::EntityState> World::getEntityStates() const
{
    // NETCOM_STUB
    return std::vector<ArenaMessages::EntityState>();
}

ArenaMessages::EntityState World::getEntityState([[maybe_unused]] const Entity &entity)
{
    // NETCOM_STUB
    return ArenaMessages::EntityState();
}

void World::buildMap()
{
    // NETCOM_STUB
}

uint16_t World::getFreeEntityId() const
{
    // NETCOM_STUB
    return 0;
}

void World::getSpawnPosition([[maybe_unused]] int32_t &positionX,
                             [[maybe_unused]] int32_t &positionY)
{
    // NETCOM_STUB
}

} // namespace netcom::World
