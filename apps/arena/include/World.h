#ifndef NETCOM_WORLD_H
#define NETCOM_WORLD_H

#include <cstddef>
#include <cstdint>
#include <map>
#include <random>
#include <vector>

#include "../include/ArenaDefinitions.h"
#include "../include/ArenaMessages.h"

namespace netcom::World {

/*
 * Entity of a world in world units, the simulation state that the wire carries only in quantised form.
 */
struct Entity
{
    uint16_t entityId = 0; // id of the entity in its room, never zero
    ArenaDefinitions::EntityKindType entityKindType
        = ArenaDefinitions::EntityKindType::UNKNOWN; // kind of the entity
    int32_t positionX = 0;                           // world units from the west border
    int32_t positionY = 0;                           // world units from the north border
    ArenaDefinitions::DirectionType directionType
        = ArenaDefinitions::DirectionType::UNKNOWN; // facing of the entity
    int32_t health = 0;                             // health of a player, zero for the other kinds
    uint16_t ownerId = 0; // player that fired a projectile, zero for the other kinds
    uint32_t timerTicks
        = 0; // ticks left of a projectile, of a dead player until respawn or of a taken pickup
    uint32_t cooldownTicks = 0; // ticks until the player may fire again
    uint32_t score = 0;         // hits of the player in this match
    uint8_t entityFlags = 0;    // ENTITY_ALIVE, ENTITY_FIRING and ENTITY_HIT bits
};

/*
 * Input of one player for one tick as the world applies it.
 */
struct PlayerInput
{
    uint16_t entityId = 0;  // player of the input
    uint64_t sequence = 0;  // input sequence of the session, kept for the acknowledgement
    uint8_t inputFlags = 0; // input flags, only the defined bits
};

class World final
{
public:
    /*
     * Deterministic arena of one room: the same seed and the same inputs per tick give the same state on every build.
     * Every position, speed and distance is an integer in world units, CELL_SIZE units per map cell.
     * Random numbers are the raw output of an mt19937 taken modulo, std distributions differ between libraries.
     * The map comes from the seed: a border wall, WALL_SEGMENT_COUNT straight wall segments and PICKUP_COUNT pickups.
     * A step applies the inputs in rising entity id order, then moves the projectiles, then hits, pickups and timers.
     * A freed entity id returns only after ENTITY_ID_REUSE_TICKS, so no client mixes an old entity with a new one.
     * Iteration runs over ordered containers only, an unordered container would make the order depend on the library.
     */
    explicit World(uint64_t seed);
    ~World() = default;

    // default copy constructor and copy assignment operator
    World(const World &) = default;
    World &operator=(const World &) = default;

    // default move constructor and move assignment operator
    World(World &&) = default;
    World &operator=(World &&) = default;

public:
    /*
     * Spawn a player on a free floor cell chosen by the seeded random source and get its entity id.
     * Get zero when the room holds the maximum of players or entities.
     */
    [[nodiscard]] uint16_t addPlayer();

    /*
     * Remove a player, its projectiles in flight stay until they end, get false for an unknown player.
     */
    [[nodiscard]] bool removePlayer(uint16_t entityId);

    /*
     * Run one tick with the inputs of this tick, a player without an input stands still.
     * An input of an unknown or dead player is ignored, at most one input per player is applied.
     */
    void step(const std::vector<PlayerInput> &playerInputs);

    /*
     * Get a player moved by the input flags against the walls, the one movement rule of the room and the prediction.
     * A diagonal moves on both axes, an axis that would enter a wall keeps its position, so a player slides along walls.
     */
    [[nodiscard]] Entity getMovedPlayer(const Entity &entity, uint8_t inputFlags) const;

public:
    /*
     * Get the number of ticks run.
     */
    [[nodiscard]] uint64_t getTick() const;

    /*
     * Get the seed of the world.
     */
    [[nodiscard]] uint64_t getSeed() const;

    /*
     * Get the entities by rising id.
     */
    [[nodiscard]] const std::map<uint16_t, Entity> &getEntities() const;

    /*
     * Get an entity, false for an unknown id.
     */
    [[nodiscard]] bool getEntity(uint16_t entityId, Entity &entity) const;

    /*
     * Get the number of players.
     */
    [[nodiscard]] size_t getPlayerCount() const;

    /*
     * Get whether a map cell is a wall, cells outside the map count as walls.
     */
    [[nodiscard]] bool getWall(int32_t column, int32_t row) const;

    /*
     * Get whether the straight line between two points in world units crosses no wall cell.
     */
    [[nodiscard]] bool getLineOfSight(int32_t fromX, int32_t fromY, int32_t toX, int32_t toY) const;

    /*
     * Get the CRC32 of the tick and every entity field in rising id order, the checksum of the replays.
     * The fields enter in network byte order, so the checksum is the same on every platform.
     */
    [[nodiscard]] uint32_t getChecksum() const;

    /*
     * Get the wire states of the entities by rising id.
     */
    [[nodiscard]] std::vector<ArenaMessages::EntityState> getEntityStates() const;

    /*
     * Get the wire state of one entity.
     */
    [[nodiscard]] static ArenaMessages::EntityState getEntityState(const Entity &entity);

private:
    /*
     * Build the walls and the pickups of the map from the seed.
     */
    void buildMap();

    /*
     * Get the lowest entity id that is free and not waiting for its reuse delay, zero when none is.
     */
    [[nodiscard]] uint16_t getFreeEntityId() const;

    /*
     * Choose a free floor cell with the random source and get its centre in world units.
     */
    void getSpawnPosition(int32_t &positionX, int32_t &positionY);

private:
    uint64_t seed;                       // seed of the map and the spawns
    uint64_t tick;                       // ticks run
    std::mt19937 random;                 // random source of the map and the spawns
    std::vector<uint8_t> walls;          // wall flag of every map cell, row by row
    std::map<uint16_t, Entity> entities; // entities by rising id
    std::map<uint16_t, uint64_t>
        releasedEntityIds; // freed entity ids and the tick from which they return
};

} // namespace netcom::World

#endif // NETCOM_WORLD_H
