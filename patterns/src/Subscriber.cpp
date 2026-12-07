#include "../include/Subscriber.h"

namespace netcom::Subscriber {

Subscriber::Subscriber(Context::Context &context,
                       SubscriberHandler::SubscriberHandler &subscriberHandler,
                       const std::string_view name,
                       const bool conflated)
    : subscriberHandler(subscriberHandler)
    , conflated(conflated)
    , socket(context, Definitions::SocketType::SUB, name)
    , sequenceTracker()
    , publicationCount(0)
{
    // NETCOM_STUB
}

Subscriber::~Subscriber()
{
    // NETCOM_STUB
}

Definitions::SocketStatusType Subscriber::open(
    [[maybe_unused]] const std::string &endpoint,
    [[maybe_unused]] const SocketOptions::SocketOptions &socketOptions)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Subscriber::subscribe([[maybe_unused]] const std::string_view prefix)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Subscriber::unsubscribe([[maybe_unused]] const std::string_view prefix)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::MessageStatusType Subscriber::onReceivedMessage(
    [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

void Subscriber::close()
{
    // NETCOM_STUB
}

Socket::Socket &Subscriber::getSocket()
{
    // NETCOM_STUB
    return this->socket;
}

uint64_t Subscriber::getPublicationCount() const
{
    // NETCOM_STUB
    return 0;
}

const SequenceTracker::SequenceTracker &Subscriber::getSequenceTracker() const
{
    // NETCOM_STUB
    return this->sequenceTracker;
}

} // namespace netcom::Subscriber
