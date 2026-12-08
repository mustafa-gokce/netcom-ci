#ifndef NETCOM_REPLAY_HANDLER_H
#define NETCOM_REPLAY_HANDLER_H

#include <cstdint>
#include <string>

#include "../../../message/include/MessageJournal.h"

namespace netcom::ReplayHandler {

class ReplayHandler
{
public:
    /*
     * Listener of a replay, called in the thread that runs the replayer.
     */
    ReplayHandler() = default;
    virtual ~ReplayHandler();

    // delete copy constructor and copy assignment operator
    ReplayHandler(const ReplayHandler &) = delete;
    ReplayHandler &operator=(const ReplayHandler &) = delete;

    // delete move constructor and move assignment operator
    ReplayHandler(ReplayHandler &&) = delete;
    ReplayHandler &operator=(ReplayHandler &&) = delete;

public:
    /*
     * Listen for a record of the recording at its time.
     */
    virtual void onReplayedRecord(const MessageJournal::JournalRecord &journalRecord) = 0;

    /*
     * Listen for corrupt bytes that the replay skipped, with the offset in the file where they start.
     */
    virtual void onSkippedBytes(const std::string &fileName, uint64_t offset, uint64_t byteCount) = 0;
};

} // namespace netcom::ReplayHandler

#endif // NETCOM_REPLAY_HANDLER_H
