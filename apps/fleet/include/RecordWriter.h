#ifndef NETCOM_RECORD_WRITER_H
#define NETCOM_RECORD_WRITER_H

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <zmq.hpp>

#include "../../../core/include/Clock.h"
#include "../../../message/include/MessageJournal.h"
#include "../../../transport/include/Context.h"
#include "../../../transport/include/GenericWorker.h"
#include "../../../transport/include/Reactor.h"
#include "../../../transport/include/Socket.h"
#include "../include/RecordingIndex.h"

namespace netcom::RecordWriter {

class RecordWriter final : public GenericWorker::GenericWorker
{
public:
    /*
     * The writer thread of the recorder: it pulls the batches of the receiving thread over inproc.
     * It appends them to the current journal file, so a slow disk never stalls the sockets of the network.
     * A message is the record type frame of two bytes, big-endian, and the envelope frame of the batch.
     * The journal rotates when its file passes the rotate size.
     * The index is saved at every rotation and with every flush.
     * The journal is flushed every recorder flush period and when the writer stops.
     * A record that cannot be written is counted and the writer opens the next file, it never stops in silence.
     */
    explicit RecordWriter(Context::Context &context,
                          const Clock::Clock &clock,
                          std::string_view name,
                          const std::string &inputEndpoint,
                          const std::string &directory,
                          uint64_t rotateSize);
    ~RecordWriter() final;

    // delete copy constructor and copy assignment operator
    RecordWriter(const RecordWriter &) = delete;
    RecordWriter &operator=(const RecordWriter &) = delete;

    // delete move constructor and move assignment operator
    RecordWriter(RecordWriter &&) = delete;
    RecordWriter &operator=(RecordWriter &&) = delete;

public:
    /*
     * Get the number of records written.
     */
    [[nodiscard]] uint64_t getRecordCount() const;

    /*
     * Get the number of records that could not be written.
     */
    [[nodiscard]] uint64_t getFailedCount() const;

    /*
     * Get the number of journal files of this run.
     */
    [[nodiscard]] uint64_t getFileCount() const;

protected:
    /*
     * Load the index, open the next journal file and bind the inproc PULL in the thread of the writer.
     */
    [[nodiscard]] bool openSockets(Reactor::Reactor &reactor) final;

    /*
     * Flush and close the journal, save the index and close the socket.
     */
    void closeSockets() final;

    /*
     * Append one batch to the journal and rotate it when it is full.
     */
    void onReceivedMessage(size_t socketIndex, std::vector<zmq::message_t> &frames) final;

    /*
     * Flush the journal and save the index every flush period.
     */
    void maintain(std::chrono::milliseconds currentTime) final;

private:
    /*
     * Close the current journal file and open the next one in the index.
     */
    [[nodiscard]] bool rotate();

private:
    const std::string inputEndpoint;               // inproc endpoint of the receiving thread
    const uint64_t rotateSize;                     // bytes after which the journal rotates
    Socket::Socket inputSocket;                    // inproc PULL
    RecordingIndex::RecordingIndex recordingIndex; // index of the directory
    std::unique_ptr<MessageJournal::MessageJournal> journal; // current journal file
    uint64_t fileSize;                                       // bytes of the current journal file
    std::chrono::milliseconds nextFlushTime;                 // steady time of the next flush
    std::atomic<uint64_t> recordCount;                       // records written
    std::atomic<uint64_t> failedCount;                       // records that failed
    std::atomic<uint64_t> fileCount;                         // journal files of this run
};

} // namespace netcom::RecordWriter

#endif // NETCOM_RECORD_WRITER_H
