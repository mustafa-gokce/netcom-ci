#include "../include/Recorder.h"

#include "../../../core/include/Endpoint.h"

namespace netcom::Recorder {

Recorder::Recorder(Context::Context &context,
                   const Clock::Clock &clock,
                   const std::string_view name,
                   const std::vector<std::string> &sourceEndpoints,
                   const std::string &directory,
                   const uint64_t rotateSize,
                   const SocketOptions::SocketOptions &sourceSocketOptions)
    : GenericWorker::GenericWorker(context, clock, name)
    , sourceEndpoints(sourceEndpoints)
    , sourceSocketOptions(sourceSocketOptions)
    , writerEndpoint(Endpoint::getInprocEndpoint(std::string(name) + ".writer"))
    , recordWriter(context,
                   clock,
                   std::string(name) + ".writer",
                   this->writerEndpoint,
                   directory,
                   rotateSize)
    , sourceSocket(context, Definitions::SocketType::PULL, std::string(name) + ".source")
    , writerSocket(context, Definitions::SocketType::PUSH, std::string(name) + ".push")
    , sourceIndex(0)
    , receivedCount(0)
    , malformedCount(0)
{
    // NETCOM_STUB
}

Recorder::~Recorder()
{
    // stop the thread while the members still exist
    this->stop();
}

uint64_t Recorder::getReceivedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Recorder::getMalformedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Recorder::getRecordCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Recorder::getFailedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Recorder::getFileCount() const
{
    // NETCOM_STUB
    return 0;
}

bool Recorder::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void Recorder::closeSockets()
{
    // NETCOM_STUB
}

void Recorder::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                 [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void Recorder::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::Recorder
