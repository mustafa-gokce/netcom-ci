#ifndef NETCOM_REPLAY_PLAYER_H
#define NETCOM_REPLAY_PLAYER_H

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "../../../message/include/MessageJournal.h"
#include "../include/World.h"

namespace netcom::ReplayPlayer {

/*
 * Result of a replay.
 */
struct ReplayResult
{
    uint32_t roomId = 0;            // room of the match
    uint64_t seed = 0;              // seed of the match
    uint64_t tickCount = 0;         // ticks replayed
    uint64_t checksumCount = 0;     // recorded checksums compared
    uint64_t mismatchCount = 0;     // recorded checksums that the replay did not reach
    uint64_t firstMismatchTick = 0; // tick of the first mismatch, zero for none
    uint32_t finalChecksum = 0;     // checksum of the world after the last tick
    size_t skippedByteCount = 0;    // bytes of torn or damaged records that were skipped
    bool ended = false;             // file holds the end record, false for a match cut by a crash
};

/*
 * Get the result as one line of text, such as "replay: room 9 seed 2 ticks 600 checksums 30 mismatches 0".
 */
[[nodiscard]] std::string getReplayResultText(const ReplayResult &replayResult);

class ReplayPlayer final
{
public:
    /*
     * Player of a recorded match: it rebuilds the world from the seed and feeds it the recorded inputs (added in L103).
     * The file is read with the streaming reader, so a match cut by a crash replays up to the torn record.
     * A record of an unknown type or of an arena version that this build does not know ends the replay with false.
     * A checksum mismatch is counted and the replay goes on, the first mismatch names the tick where the builds parted.
     */
    ReplayPlayer();
    ~ReplayPlayer();

    // delete copy constructor and copy assignment operator
    ReplayPlayer(const ReplayPlayer &) = delete;
    ReplayPlayer &operator=(const ReplayPlayer &) = delete;

    // delete move constructor and move assignment operator
    ReplayPlayer(ReplayPlayer &&) = delete;
    ReplayPlayer &operator=(ReplayPlayer &&) = delete;

public:
    /*
     * Read the records of a replay file and check its header, get false for a file without a valid header.
     */
    [[nodiscard]] bool load(const std::string &path);

    /*
     * Replay the next tick, get false at the end of the records or on a malformed record.
     */
    [[nodiscard]] bool stepTick();

    /*
     * Replay every remaining tick and get the result, false for a malformed record.
     */
    [[nodiscard]] bool play(ReplayResult &replayResult);

public:
    /*
     * Get the world at the current tick, the view of netcom_arena_replay draws it.
     */
    [[nodiscard]] const World::World &getWorld() const;

    /*
     * Get the result so far.
     */
    [[nodiscard]] ReplayResult getReplayResult() const;

    /*
     * Get the tick period of the match.
     */
    [[nodiscard]] std::chrono::milliseconds getTickPeriod() const;

    /*
     * Get whether every record is replayed.
     */
    [[nodiscard]] bool getEnded() const;

private:
    std::vector<MessageJournal::JournalRecord> journalRecords; // records of the file
    size_t recordIndex;                                        // next record to replay
    World::World world;                   // replayed world, rebuilt from the seed on the load
    std::chrono::milliseconds tickPeriod; // tick period of the match
    ReplayResult replayResult;            // result so far
};

} // namespace netcom::ReplayPlayer

#endif // NETCOM_REPLAY_PLAYER_H
