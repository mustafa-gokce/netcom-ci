#include "../include/RecordWriter.h"

namespace netcom::RecordWriter {

RecordWriter::RecordWriter(Context::Context &context,
                           const Clock::Clock &clock,
                           const std::string_view name,
                           const std::string &inputEndpoint,
                           const std::string &directory,
                           const uint64_t rotateSize)
    : GenericWorker::GenericWorker(context, clock, name)
    , inputEndpoint(inputEndpoint)
    , rotateSize(rotateSize)
    , inputSocket(context, Definitions::SocketType::PULL, std::string(name) + ".input")
    , recordingIndex(directory)
    , journal()
    , fileSize(0)
    , nextFlushTime(std::chrono::milliseconds::zero())
    , recordCount(0)
    , failedCount(0)
    , fileCount(0)
{
    // NETCOM_STUB
}

RecordWriter::~RecordWriter()
{
    // stop the thread while the members still exist
    this->stop();
}

uint64_t RecordWriter::getRecordCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t RecordWriter::getFailedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t RecordWriter::getFileCount() const
{
    // NETCOM_STUB
    return 0;
}

bool RecordWriter::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void RecordWriter::closeSockets()
{
    // NETCOM_STUB
}

void RecordWriter::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                     [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void RecordWriter::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

bool RecordWriter::rotate()
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::RecordWriter
