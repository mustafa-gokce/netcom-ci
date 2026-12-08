#include "../include/AuditPublisher.h"

namespace netcom::AuditPublisher {

AuditPublisher::AuditPublisher(Context::Context &context,
                               const Clock::Clock &clock,
                               const std::string &databasePath,
                               const std::string &shardName,
                               const std::string &endpoint,
                               const SocketOptions::SocketOptions &socketOptions)
    : GenericWorker::GenericWorker(context, clock, "audit-publisher")
    , databasePath(databasePath)
    , shardName(shardName)
    , endpoint(endpoint)
    , socketOptions(socketOptions)
    , ledgerDatabase()
    , publisher()
    , endpointMutex()
    , boundEndpoint()
    , publishedSequence(0)
    , publishedCount(0)
    , lastPollTime(std::chrono::milliseconds::zero())
    , lastHeadTime(std::chrono::milliseconds::zero())
{
    // NETCOM_STUB
}

AuditPublisher::~AuditPublisher()
{
    // the thread uses the members of this class, so it must end before they are destroyed
    this->stop();
}

std::string AuditPublisher::getEndpoint() const
{
    // NETCOM_STUB
    return {};
}

uint64_t AuditPublisher::getPublishedSequence() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t AuditPublisher::getPublishedCount() const
{
    // NETCOM_STUB
    return 0;
}

bool AuditPublisher::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void AuditPublisher::closeSockets()
{
    // NETCOM_STUB
}

void AuditPublisher::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                       [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void AuditPublisher::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::AuditPublisher
