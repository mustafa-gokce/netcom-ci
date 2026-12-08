#include "../include/Worker.h"

#include "../include/JobqSettings.h"

namespace netcom::Worker {

std::string_view fromServiceType([[maybe_unused]] const ServiceType serviceType)
{
    // NETCOM_STUB
    return {};
}

ServiceType toServiceType([[maybe_unused]] const std::string_view serviceType)
{
    // NETCOM_STUB
    return ServiceType::UNKNOWN;
}

Worker::Worker(Context::Context &context,
               const Clock::Clock &clock,
               const WorkerConfiguration &workerConfiguration)
    : ReactorHandler::ReactorHandler()
    , context(context)
    , clock(clock)
    , workerConfiguration(workerConfiguration)
    , socket(context, Definitions::SocketType::DEALER, "jobq-worker")
    , retryPolicy(workerConfiguration.seed)
    , retryReport()
    , reactor(nullptr)
    , socketIndex(0)
    , endpointIndex(0)
    , workerStateType(JobqDefinitions::WorkerStateType::UNKNOWN)
    , runningJobs()
    , draining(false)
    , drained(false)
    , crashRequested(false)
    , exhausted(false)
    , reconnectAttempt(0)
    , reconnectCount(0)
    , finishedCount(0)
    , heartbeatCounter(0)
    , brokerSeenTime(std::chrono::milliseconds::zero())
    , lastHeartbeatTime(std::chrono::milliseconds::zero())
    , reconnectTime(std::chrono::milliseconds::zero())
{
    // NETCOM_STUB
}

Worker::~Worker()
{
    // NETCOM_STUB
}

bool Worker::open([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void Worker::close()
{
    // NETCOM_STUB
}

void Worker::startDrain()
{
    // NETCOM_STUB
}

void Worker::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                               [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void Worker::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

JobqDefinitions::WorkerStateType Worker::getWorkerStateType() const
{
    // NETCOM_STUB
    return JobqDefinitions::WorkerStateType::UNKNOWN;
}

bool Worker::getDrained() const
{
    // NETCOM_STUB
    return false;
}

bool Worker::getCrashRequested() const
{
    // NETCOM_STUB
    return false;
}

bool Worker::getExhausted() const
{
    // NETCOM_STUB
    return false;
}

RetryReport::RetryReport Worker::getRetryReport() const
{
    // NETCOM_STUB
    return RetryReport::RetryReport();
}

uint64_t Worker::getFinishedCount() const
{
    // NETCOM_STUB
    return 0;
}

size_t Worker::getRunningCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Worker::getReconnectCount() const
{
    // NETCOM_STUB
    return 0;
}

std::string Worker::getEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

void Worker::onJobMessage([[maybe_unused]] const JobqMessages::JobMessage &jobMessage,
                          [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

bool Worker::sendResult([[maybe_unused]] const RunningJob &runningJob,
                        [[maybe_unused]] const JobqDefinitions::JobqStatusType jobqStatusType,
                        [[maybe_unused]] const std::vector<uint8_t> &payload)
{
    // NETCOM_STUB
    return false;
}

void Worker::sendChunks([[maybe_unused]] RunningJob &runningJob)
{
    // NETCOM_STUB
}

bool Worker::reconnect([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return false;
}

bool Worker::sendEnvelope([[maybe_unused]] const uint16_t messageType,
                          [[maybe_unused]] const std::vector<uint8_t> &body,
                          [[maybe_unused]] zmq::message_t *dataFrame)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::Worker
