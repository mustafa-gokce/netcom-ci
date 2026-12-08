#include "../include/Broker.h"

#include "../include/JobqSettings.h"

namespace netcom::Broker {

Broker::Broker(Context::Context &context,
               const Clock::Clock &clock,
               const BrokerConfiguration &brokerConfiguration)
    : ReactorHandler::ReactorHandler()
    , context(context)
    , clock(clock)
    , brokerConfiguration(brokerConfiguration)
    , clientSocket(context, Definitions::SocketType::ROUTER, "jobq-clients")
    , workerSocket(context, Definitions::SocketType::ROUTER, "jobq-workers")
    , statisticsPublisher(context, clock, "jobq-statistics", Definitions::SocketType::PUB, false)
    , brokerPair(context, clock, brokerConfiguration.pairRoleType, brokerConfiguration.brokerName)
    , zapHandler(context, clock, AccessPolicy::AccessPolicy())
    , brokerSecurity(JobqSettings::CLIENT_BURST_COUNT,
                     JobqSettings::CLIENT_REFILL_PERIOD_MSEC,
                     JobqSettings::MAXIMUM_CLIENT_QUEUED_JOB_COUNT)
    , brokerStatistics(brokerConfiguration.brokerName, JobqSettings::WAIT_SAMPLE_COUNT)
    , brokerJournal(clock, brokerConfiguration.journalPath, brokerConfiguration.flushEveryRecord)
    , jobTable(JobqSettings::MAXIMUM_RETAINED_JOB_COUNT,
               JobqSettings::RESULT_RETENTION_PERIOD_MSEC,
               1)
    , heartbeatTracker(JobqSettings::WORKER_EXPIRY_TIMEOUT_MSEC)
    , serviceQueues()
    , workerSelectors()
    , workerRecords()
    , clientRecords()
    , clientSocketIndex(0)
    , workerSocketIndex(0)
    , opened(false)
    , draining(false)
    , fatal(false)
    , drainStartTime(std::chrono::milliseconds::zero())
    , lastHeartbeatTime(std::chrono::milliseconds::zero())
    , heartbeatCounter(0)
{
    // NETCOM_STUB
}

Broker::~Broker()
{
    // NETCOM_STUB
}

bool Broker::open([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void Broker::close()
{
    // NETCOM_STUB
}

void Broker::startDrain()
{
    // NETCOM_STUB
}

void Broker::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                               [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void Broker::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

bool Broker::getDrained() const
{
    // NETCOM_STUB
    return false;
}

bool Broker::getFatal() const
{
    // NETCOM_STUB
    return false;
}

JobqDefinitions::PairStateType Broker::getPairStateType() const
{
    // NETCOM_STUB
    return JobqDefinitions::PairStateType::UNKNOWN;
}

std::vector<ControlMessages::ControlStatistic> Broker::getControlStatistics() const
{
    // NETCOM_STUB
    return std::vector<ControlMessages::ControlStatistic>();
}

std::vector<JobqMessages::ServiceStatistic> Broker::getServiceStatistics() const
{
    // NETCOM_STUB
    return std::vector<JobqMessages::ServiceStatistic>();
}

size_t Broker::getJobCount([[maybe_unused]] const JobqDefinitions::JobStateType jobStateType) const
{
    // NETCOM_STUB
    return 0;
}

size_t Broker::getWorkerCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Broker::getCount([[maybe_unused]] const BrokerStatistics::CounterType counterType) const
{
    // NETCOM_STUB
    return 0;
}

std::string Broker::getClientEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::string Broker::getWorkerEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::string Broker::getStatisticsEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::string Broker::getStateEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

void Broker::onClientMessage([[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void Broker::onWorkerMessage([[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void Broker::onSubmitRequest([[maybe_unused]] const std::string &clientName,
                             [[maybe_unused]] const Envelope::Envelope &envelope,
                             [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void Broker::onReadyMessage([[maybe_unused]] const std::vector<uint8_t> &routingId,
                            [[maybe_unused]] const std::string &userId,
                            [[maybe_unused]] const Envelope::Envelope &envelope,
                            [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void Broker::onResultMessage([[maybe_unused]] const std::string &workerName,
                             [[maybe_unused]] const Envelope::Envelope &envelope,
                             [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void Broker::dispatchJobs([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void Broker::removeWorker([[maybe_unused]] const std::string &workerName,
                          [[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

void Broker::expireJobs([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

bool Broker::sendToClient([[maybe_unused]] const std::string &clientName,
                          [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
    return false;
}

bool Broker::sendToWorker([[maybe_unused]] const std::vector<uint8_t> &routingId,
                          [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
    return false;
}

void Broker::publishTrace([[maybe_unused]] const JobTable::Job &job,
                          [[maybe_unused]] const JobqDefinitions::JobEventType jobEventType,
                          [[maybe_unused]] const JobqDefinitions::JobqStatusType jobqStatusType)
{
    // NETCOM_STUB
}

} // namespace netcom::Broker
