#include "../include/IngestProxy.h"

namespace netcom::IngestProxy {

IngestProxy::IngestProxy(Context::Context &context,
                         const Clock::Clock &clock,
                         const std::string_view name,
                         const IngestProxyConfiguration &ingestProxyConfiguration)
    : GenericWorker::GenericWorker(context, clock, name)
    , ingestProxyConfiguration(ingestProxyConfiguration)
    , ingestSocket(context, Definitions::SocketType::XSUB, std::string(name) + ".ingest")
    , publicSocket(context, Definitions::SocketType::XPUB, std::string(name) + ".public")
    , alerterSocket()
    , upstreamSocket()
    , ingestIndex(0)
    , publicIndex(0)
    , alerterIndex(0)
    , upstreamIndex(0)
    , subscriptionCounts()
    , alerterPending()
    , topicAccessTable()
    , accessControlled(false)
    , statisticsMutex()
    , nextTopicAccessTable()
    , nextTopicAccessTableSet(false)
    , ingestStatistics()
    , prefixCounters()
    , boundIngestEndpoint()
    , boundPublicEndpoint()
    , boundAlerterEndpoint()
{
    // NETCOM_STUB
}

IngestProxy::~IngestProxy()
{
    // stop the thread while the members still exist
    this->stop();
}

void IngestProxy::setTopicAccessTable(
    [[maybe_unused]] const std::shared_ptr<const TopicAccessTable::TopicAccessTable>
        &topicAccessTable)
{
    // NETCOM_STUB
}

IngestStatistics IngestProxy::getIngestStatistics() const
{
    // NETCOM_STUB
    return {};
}

std::map<std::string, PrefixCounter> IngestProxy::getPrefixCounters() const
{
    // NETCOM_STUB
    return {};
}

std::string IngestProxy::getIngestEndpoint() const
{
    // NETCOM_STUB
    return {};
}

std::string IngestProxy::getPublicEndpoint() const
{
    // NETCOM_STUB
    return {};
}

std::string IngestProxy::getAlerterEndpoint() const
{
    // NETCOM_STUB
    return {};
}

bool IngestProxy::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void IngestProxy::closeSockets()
{
    // NETCOM_STUB
}

void IngestProxy::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                    [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void IngestProxy::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void IngestProxy::onReceivedPublication([[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void IngestProxy::onReceivedSubscription([[maybe_unused]] const size_t socketIndex,
                                         [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void IngestProxy::sendPendingAlerterMessages()
{
    // NETCOM_STUB
}

} // namespace netcom::IngestProxy
