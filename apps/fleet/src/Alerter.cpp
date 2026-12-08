#include "../include/Alerter.h"

namespace netcom::Alerter {

Alerter::Alerter(Context::Context &context,
                 const Clock::Clock &clock,
                 const std::string_view name,
                 const std::string &feedEndpoint,
                 const std::vector<std::string> &prefixes,
                 const std::string &rulesText,
                 const SocketOptions::SocketOptions &feedSocketOptions,
                 const uint32_t seed)
    : GenericWorker::GenericWorker(context, clock, name)
    , SubscriberHandler::SubscriberHandler()
    , feedEndpoint(feedEndpoint)
    , prefixes(prefixes)
    , rulesText(rulesText)
    , feedSocketOptions(feedSocketOptions)
    , alertRules()
    , subscriber()
    , subscriberIndex(0)
    , lastHeardTime(std::chrono::milliseconds::zero())
    , retryPolicy(seed)
    , resubscribeAttempt(0)
    , nextResubscribeTime(std::chrono::milliseconds::zero())
    , eventMutex()
    , alertEvents()
    , alerterStatistics()
{
    // NETCOM_STUB
}

Alerter::~Alerter()
{
    // stop the thread while the members still exist
    this->stop();
}

std::vector<AlertRules::AlertEvent> Alerter::takeAlertEvents()
{
    // NETCOM_STUB
    return {};
}

AlerterStatistics Alerter::getAlerterStatistics() const
{
    // NETCOM_STUB
    return {};
}

void Alerter::onReceivedPublication([[maybe_unused]] const std::string &topic,
                                    [[maybe_unused]] const Envelope::Envelope &envelope)
{
    // NETCOM_STUB
}

void Alerter::onReceivedGap([[maybe_unused]] const std::string &topic,
                            [[maybe_unused]] const uint64_t firstMissing,
                            [[maybe_unused]] const uint64_t lastMissing)
{
    // NETCOM_STUB
}

bool Alerter::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void Alerter::closeSockets()
{
    // NETCOM_STUB
}

void Alerter::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void Alerter::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void Alerter::keepAlertEvents([[maybe_unused]] const std::vector<AlertRules::AlertEvent> &alertEvents)
{
    // NETCOM_STUB
}

} // namespace netcom::Alerter
