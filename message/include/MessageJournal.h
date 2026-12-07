#ifndef NETCOM_MESSAGE_JOURNAL_H
#define NETCOM_MESSAGE_JOURNAL_H

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

namespace netcom::MessageJournal {

/*
 * Record of a journal: an array of sequence, wall time, record type, payload and the CRC32 of the first four fields.
 */
struct JournalRecord
{
    uint64_t sequence = 0; // sequence of the record, one more than before
    std::chrono::milliseconds wallTime
        = std::chrono::milliseconds::zero(); // wall time at which the record was appended
    uint16_t recordType = 0;                 // type of the payload, chosen by the user
    std::vector<uint8_t> payload;            // MessagePack bytes of the payload
};

/*
 * Get the bytes of a record with its CRC32, empty for a payload above the maximum binary size.
 */
[[nodiscard]] std::vector<uint8_t> getJournalRecordBytes(const JournalRecord &journalRecord);

/*
 * Read every intact record of a journal file, records that fail their CRC32 and a torn tail are skipped and counted.
 * Get false when the file can not be opened.
 */
[[nodiscard]] bool readJournalRecords(const std::string &path,
                                      std::vector<JournalRecord> &journalRecords,
                                      size_t &skippedByteCount);

class MessageJournal final
{
public:
    /*
     * Append-only file of records, flushed after every record or on flush.
     * A flushed record survives a crash of the process, not a power cut, because the system may still hold it.
     * A torn record of a crash stays in the file, readers skip it by its CRC32 and find the next record.
     */
    explicit MessageJournal(const std::string &path, bool flushEveryRecord);
    ~MessageJournal();

    // delete copy constructor and copy assignment operator
    MessageJournal(const MessageJournal &) = delete;
    MessageJournal &operator=(const MessageJournal &) = delete;

    // delete move constructor and move assignment operator
    MessageJournal(MessageJournal &&) = delete;
    MessageJournal &operator=(MessageJournal &&) = delete;

public:
    /*
     * Open the file for appending, the sequence continues after the last intact record of an existing file.
     */
    [[nodiscard]] bool open();

    /*
     * Append a record with the next sequence and get false when it could not be written.
     */
    [[nodiscard]] bool append(uint16_t recordType,
                              std::chrono::milliseconds wallTime,
                              const std::vector<uint8_t> &payload);

    /*
     * Hand the written records to the system.
     */
    [[nodiscard]] bool flush();

    /*
     * Flush and close the file.
     */
    void close();

public:
    /*
     * Get whether the file is open.
     */
    [[nodiscard]] bool getOpened() const;

    /*
     * Get the path of the file.
     */
    [[nodiscard]] std::string getPath() const;

    /*
     * Get the sequence of the next record.
     */
    [[nodiscard]] uint64_t getNextSequence() const;

private:
    const std::string path;      // path of the file
    const bool flushEveryRecord; // flush after every record
    std::ofstream stream;        // stream of the file
    uint64_t nextSequence;       // sequence of the next record
};

} // namespace netcom::MessageJournal

#endif // NETCOM_MESSAGE_JOURNAL_H
