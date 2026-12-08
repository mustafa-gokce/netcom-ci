#include "../include/DurableIngest.h"

namespace netcom::DurableIngest {

DurableIngest::DurableIngest(Context::Context &context,
                             const Clock::Clock &clock,
                             const std::string_view name,
                             const std::string &inputEndpoint,
                             const std::string &outputEndpoint,
                             const SocketOptions::SocketOptions &inputSocketOptions,
                             const SocketOptions::SocketOptions &outputSocketOptions)
    : GenericWorker::GenericWorker(context, clock, name)
    , inputEndpoint(inputEndpoint)
    , outputEndpoint(outputEndpoint)
    , inputSocketOptions(inputSocketOptions)
    , outputSocketOptions(outputSocketOptions)
    , inputSocket(context, Definitions::SocketType::PULL, std::string(name) + ".input")
    , outputSocket(context, Definitions::SocketType::PUSH, std::string(name) + ".output")
    , pendingFrames()
    , pending(false)
    , stopRequested(false)
    , topicAccessTable()
    , statisticsMutex()
    , nextTopicAccessTable()
    , nextTopicAccessTableSet(false)
    , durableStatistics()
    , blocked(false)
    , boundInputEndpoint()
    , boundOutputEndpoint()
{
    // NETCOM_STUB
}

DurableIngest::~DurableIngest()
{
    // stop the thread while the members still exist
    this->stop();
}

void DurableIngest::stop()
{
    // NETCOM_STUB
}

void DurableIngest::setTopicAccessTable(
    [[maybe_unused]] const std::shared_ptr<const TopicAccessTable::TopicAccessTable>
        &topicAccessTable)
{
    // NETCOM_STUB
}

DurableStatistics DurableIngest::getDurableStatistics() const
{
    // NETCOM_STUB
    return {};
}

bool DurableIngest::getBlocked() const
{
    // NETCOM_STUB
    return false;
}

std::string DurableIngest::getInputEndpoint() const
{
    // NETCOM_STUB
    return {};
}

std::string DurableIngest::getOutputEndpoint() const
{
    // NETCOM_STUB
    return {};
}

bool DurableIngest::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void DurableIngest::closeSockets()
{
    // NETCOM_STUB
}

void DurableIngest::runLoop([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
}

void DurableIngest::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                      [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void DurableIngest::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::DurableIngest
