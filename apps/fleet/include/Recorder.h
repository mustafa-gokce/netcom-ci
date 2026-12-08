#ifndef NETCOM_RECORDER_H
#define NETCOM_RECORDER_H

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
#include "../../../transport/include/Context.h"
#include "../../../transport/include/GenericWorker.h"
#include "../../../transport/include/Reactor.h"
#include "../../../transport/include/Socket.h"
#include "../../../transport/include/SocketOptions.h"
#include "../include/RecordWriter.h"

namespace netcom::Recorder {

class Recorder final : public GenericWorker::GenericWorker
{
public:
    /*
     * The receiving thread of the recorder in the Black Box shape.
     * A PULL connects to the durable output of one proxy node, its partition.
     * An inproc PUSH feeds the writer thread that the recorder owns.
     * The PULL takes a batch only when the inproc PUSH can take it, so a full writer queue stops the receiving.
     * Then the durable path blocks up to the devices instead of dropping.
     * A message that is not a device frame and a batch envelope is counted and dropped.
     */
    explicit Recorder(Context::Context &context,
                      const Clock::Clock &clock,
                      std::string_view name,
                      const std::vector<std::string> &sourceEndpoints,
                      const std::string &directory,
                      uint64_t rotateSize,
                      const SocketOptions::SocketOptions &sourceSocketOptions);
    ~Recorder() final;

    // delete copy constructor and copy assignment operator
    Recorder(const Recorder &) = delete;
    Recorder &operator=(const Recorder &) = delete;

    // delete move constructor and move assignment operator
    Recorder(Recorder &&) = delete;
    Recorder &operator=(Recorder &&) = delete;

public:
    /*
     * Get the number of batches received from the proxy.
     */
    [[nodiscard]] uint64_t getReceivedCount() const;

    /*
     * Get the number of messages dropped because they are not batches.
     */
    [[nodiscard]] uint64_t getMalformedCount() const;

    /*
     * Get the number of records that the writer wrote.
     */
    [[nodiscard]] uint64_t getRecordCount() const;

    /*
     * Get the number of records that the writer could not write.
     */
    [[nodiscard]] uint64_t getFailedCount() const;

    /*
     * Get the number of journal files of this run.
     */
    [[nodiscard]] uint64_t getFileCount() const;

protected:
    /*
     * Start the writer, then open the inproc PUSH and the PULL in the thread of the recorder.
     */
    [[nodiscard]] bool openSockets(Reactor::Reactor &reactor) final;

    /*
     * Close the sockets, then stop the writer so that it writes every batch that it got.
     */
    void closeSockets() final;

    /*
     * Hand a batch of the PULL to the writer.
     */
    void onReceivedMessage(size_t socketIndex, std::vector<zmq::message_t> &frames) final;

    /*
     * The recorder has no timers.
     */
    void maintain(std::chrono::milliseconds currentTime) final;

private:
    const std::vector<std::string> sourceEndpoints;         // durable outputs of the proxy nodes
    const SocketOptions::SocketOptions sourceSocketOptions; // options of the PULL
    const std::string writerEndpoint;                       // inproc endpoint of the writer
    RecordWriter::RecordWriter recordWriter;                // writer thread
    Socket::Socket sourceSocket;                            // PULL of the proxy
    Socket::Socket writerSocket;                            // inproc PUSH to the writer
    size_t sourceIndex;                                     // reactor index of the PULL
    std::atomic<uint64_t> receivedCount;                    // batches received
    std::atomic<uint64_t> malformedCount;                   // messages dropped
};

} // namespace netcom::Recorder

#endif // NETCOM_RECORDER_H
