#include "../include/ResponseCollector.h"

namespace netcom::ResponseCollector {

ResponseCollector::ResponseCollector()
    : receivedResponses()
    , retryReports()
{
    // NETCOM_STUB
}

ResponseCollector::~ResponseCollector() {}

void ResponseCollector::onReceivedResponse([[maybe_unused]] const uint64_t requestId,
                                           [[maybe_unused]] const uint16_t messageType,
                                           [[maybe_unused]] const std::vector<uint8_t> &body)
{
    // NETCOM_STUB
}

void ResponseCollector::onReceivedRetryReport(
    [[maybe_unused]] const RetryReport::RetryReport &retryReport)
{
    // NETCOM_STUB
}

void ResponseCollector::takeResponses(
    [[maybe_unused]] std::vector<ReceivedResponse> &receivedResponses)
{
    // NETCOM_STUB
}

void ResponseCollector::takeRetryReports(
    [[maybe_unused]] std::vector<RetryReport::RetryReport> &retryReports)
{
    // NETCOM_STUB
}

size_t ResponseCollector::getKeptCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::ResponseCollector
