#ifndef NETCOM_MESSAGE_STREAM_READER_H
#define NETCOM_MESSAGE_STREAM_READER_H

#include <cstddef>
#include <cstdint>
#include <vector>

#include "../../core/include/Definitions.h"
#include "../include/MessageInspector.h"
#include "../include/MessageJournal.h"

namespace netcom::MessageStreamReader {

class MessageStreamReader final
{
public:
    /*
     * The streaming boundary of msgpack-c: journal records from bytes that arrive in chunks of any size.
     * A record that fails its CRC32 or its layout is skipped byte by byte until the next intact record.
     * The buffered bytes never pass the maximum message size, so a corrupt size can not hold the reader.
     */
    MessageStreamReader();
    explicit MessageStreamReader(const MessageInspector::MessageLimits &messageLimits);
    ~MessageStreamReader();

    // delete copy constructor and copy assignment operator
    MessageStreamReader(const MessageStreamReader &) = delete;
    MessageStreamReader &operator=(const MessageStreamReader &) = delete;

    // delete move constructor and move assignment operator
    MessageStreamReader(MessageStreamReader &&) = delete;
    MessageStreamReader &operator=(MessageStreamReader &&) = delete;

public:
    /*
     * Add the next chunk of bytes.
     */
    void feed(const uint8_t *data, size_t size);

    /*
     * Get the next intact record, DECODED with a record or TRUNCATED when more bytes are needed.
     */
    [[nodiscard]] Definitions::MessageStatusType next(MessageJournal::JournalRecord &journalRecord);

    /*
     * Forget the buffered bytes and the counters.
     */
    void clear();

public:
    /*
     * Get the number of bytes that were skipped to find intact records.
     */
    [[nodiscard]] size_t getSkippedByteCount() const;

    /*
     * Get the number of bytes that wait for the rest of their record.
     */
    [[nodiscard]] size_t getBufferedSize() const;

    /*
     * Get the number of records read.
     */
    [[nodiscard]] uint64_t getRecordCount() const;

private:
    const MessageInspector::MessageLimits messageLimits; // limits of a record
    std::vector<uint8_t> buffer;                         // bytes that wait for the rest
    size_t skippedByteCount;                             // bytes skipped to find intact records
    uint64_t recordCount;                                // records read
};

} // namespace netcom::MessageStreamReader

#endif // NETCOM_MESSAGE_STREAM_READER_H
