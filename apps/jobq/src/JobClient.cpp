#include "../include/JobClient.h"

#include "../include/JobqSettings.h"

namespace netcom::JobClient {

JobClient::JobClient(Context::Context &context,
                     const Clock::Clock &clock,
                     JobClientHandler::JobClientHandler &jobClientHandler,
                     const JobClientConfiguration &jobClientConfiguration)
    : ReactorHandler::ReactorHandler()
    , RequestHandler::RequestHandler()
    , clock(clock)
    , jobClientHandler(jobClientHandler)
    , jobClientConfiguration(jobClientConfiguration)
    , routingName(jobClientConfiguration.clientName)
    , requestClient(context,
                    clock,
                    *this,
                    jobClientConfiguration.clientName,
                    jobClientConfiguration.brokerEndpoints,
                    jobClientConfiguration.seed)
    , socketIndex(0)
    , jobIdEpoch(0)
    , jobIdCounter(0)
    , unfinishedJobs()
    , requestJobs()
    , waitingJobs()
    , finishedJobIds()
    , finishedOrder()
    , lastReopenCount(0)
    , heartbeatRequestId(0)
    , heartbeatCounter(0)
    , lastSentTime(std::chrono::milliseconds::zero())
    , duplicateCount(0)
    , resubmittedCount(0)
    , failoverCount(0)
{
    // NETCOM_STUB
}

JobClient::~JobClient()
{
    // NETCOM_STUB
}

bool JobClient::open([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void JobClient::close()
{
    // NETCOM_STUB
}

JobqDefinitions::JobqStatusType JobClient::submitJob(
    [[maybe_unused]] const JobqMessages::JobHeader &jobHeader,
    [[maybe_unused]] const std::vector<uint8_t> &payload,
    [[maybe_unused]] uint64_t &jobId)
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

JobqDefinitions::JobqStatusType JobClient::discoverService(
    [[maybe_unused]] const std::string_view service, [[maybe_unused]] uint64_t &jobId)
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

JobqDefinitions::JobqStatusType JobClient::listDeadLetters(
    [[maybe_unused]] const std::string_view service, [[maybe_unused]] uint64_t &jobId)
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

void JobClient::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                  [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void JobClient::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void JobClient::onReceivedResponse([[maybe_unused]] const uint64_t requestId,
                                   [[maybe_unused]] const uint16_t messageType,
                                   [[maybe_unused]] const std::vector<uint8_t> &body)
{
    // NETCOM_STUB
}

void JobClient::onReceivedRetryReport([[maybe_unused]] const RetryReport::RetryReport &retryReport)
{
    // NETCOM_STUB
}

size_t JobClient::getUnfinishedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t JobClient::getDuplicateCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t JobClient::getResubmittedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t JobClient::getFailoverCount() const
{
    // NETCOM_STUB
    return 0;
}

std::string JobClient::getRoutingName() const
{
    // NETCOM_STUB
    return std::string();
}

std::string JobClient::getEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

bool JobClient::sendSubmission([[maybe_unused]] UnfinishedJob &unfinishedJob)
{
    // NETCOM_STUB
    return false;
}

void JobClient::onChunkMessage([[maybe_unused]] const JobqMessages::ChunkMessage &chunkMessage,
                               [[maybe_unused]] const zmq::message_t &dataFrame)
{
    // NETCOM_STUB
}

void JobClient::finishJob([[maybe_unused]] const uint64_t jobId)
{
    // NETCOM_STUB
}

uint64_t JobClient::getNextJobId()
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::JobClient
