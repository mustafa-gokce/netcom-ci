#include "../include/JobqMessages.h"

namespace netcom::JobqMessages {

SubmitRequest::SubmitRequest(const uint64_t jobId,
                             const JobHeader &jobHeader,
                             const std::vector<uint8_t> &payload)
    : GenericMessage()
    , jobId(jobId)
    , jobHeader(jobHeader)
    , payload(payload)
{
    // NETCOM_STUB
}

SubmitRequest::SubmitRequest([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : GenericMessage()
    , jobId(0)
    , jobHeader()
    , payload()
{
    // NETCOM_STUB
}

uint64_t SubmitRequest::getJobId() const
{
    // NETCOM_STUB
    return 0;
}

const JobHeader &SubmitRequest::getJobHeader() const
{
    // NETCOM_STUB
    return this->jobHeader;
}

const std::vector<uint8_t> &SubmitRequest::getPayload() const
{
    // NETCOM_STUB
    return this->payload;
}

AcceptedResponse::AcceptedResponse(const uint64_t jobId, const uint64_t queuedCount)
    : GenericMessage()
    , jobId(jobId)
    , queuedCount(queuedCount)
{
    // NETCOM_STUB
}

AcceptedResponse::AcceptedResponse([[maybe_unused]] const uint8_t *data,
                                   [[maybe_unused]] const size_t size)
    : GenericMessage()
    , jobId(0)
    , queuedCount(0)
{
    // NETCOM_STUB
}

uint64_t AcceptedResponse::getJobId() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t AcceptedResponse::getQueuedCount() const
{
    // NETCOM_STUB
    return 0;
}

RejectedResponse::RejectedResponse(const uint64_t jobId,
                                   const JobqDefinitions::JobqStatusType jobqStatusType,
                                   const uint64_t limit)
    : GenericMessage()
    , jobId(jobId)
    , jobqStatusType(jobqStatusType)
    , limit(limit)
{
    // NETCOM_STUB
}

RejectedResponse::RejectedResponse([[maybe_unused]] const uint8_t *data,
                                   [[maybe_unused]] const size_t size)
    : GenericMessage()
    , jobId(0)
    , jobqStatusType(JobqDefinitions::JobqStatusType::UNKNOWN)
    , limit(0)
{
    // NETCOM_STUB
}

uint64_t RejectedResponse::getJobId() const
{
    // NETCOM_STUB
    return 0;
}

JobqDefinitions::JobqStatusType RejectedResponse::getJobqStatusType() const
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

uint64_t RejectedResponse::getLimit() const
{
    // NETCOM_STUB
    return 0;
}

ReadyMessage::ReadyMessage(const uint8_t protocolVersion,
                           const std::string_view workerName,
                           const std::string_view service,
                           const uint32_t credit)
    : GenericMessage()
    , protocolVersion(protocolVersion)
    , workerName(workerName)
    , service(service)
    , credit(credit)
{
    // NETCOM_STUB
}

ReadyMessage::ReadyMessage([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : GenericMessage()
    , protocolVersion(0)
    , workerName()
    , service()
    , credit(0)
{
    // NETCOM_STUB
}

uint8_t ReadyMessage::getProtocolVersion() const
{
    // NETCOM_STUB
    return 0;
}

std::string ReadyMessage::getWorkerName() const
{
    // NETCOM_STUB
    return std::string();
}

std::string ReadyMessage::getService() const
{
    // NETCOM_STUB
    return std::string();
}

uint32_t ReadyMessage::getCredit() const
{
    // NETCOM_STUB
    return 0;
}

JobMessage::JobMessage(const uint64_t jobId,
                       const JobHeader &jobHeader,
                       const std::vector<uint8_t> &payload)
    : GenericMessage()
    , jobId(jobId)
    , jobHeader(jobHeader)
    , payload(payload)
{
    // NETCOM_STUB
}

JobMessage::JobMessage([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : GenericMessage()
    , jobId(0)
    , jobHeader()
    , payload()
{
    // NETCOM_STUB
}

uint64_t JobMessage::getJobId() const
{
    // NETCOM_STUB
    return 0;
}

const JobHeader &JobMessage::getJobHeader() const
{
    // NETCOM_STUB
    return this->jobHeader;
}

const std::vector<uint8_t> &JobMessage::getPayload() const
{
    // NETCOM_STUB
    return this->payload;
}

ResultMessage::ResultMessage(const uint64_t jobId,
                             const uint32_t attempt,
                             const JobqDefinitions::JobqStatusType jobqStatusType,
                             const std::vector<uint8_t> &payload,
                             const uint64_t chunkCount,
                             const uint64_t resultSize,
                             const uint32_t resultChecksum)
    : GenericMessage()
    , jobId(jobId)
    , attempt(attempt)
    , jobqStatusType(jobqStatusType)
    , payload(payload)
    , chunkCount(chunkCount)
    , resultSize(resultSize)
    , resultChecksum(resultChecksum)
{
    // NETCOM_STUB
}

ResultMessage::ResultMessage([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : GenericMessage()
    , jobId(0)
    , attempt(0)
    , jobqStatusType(JobqDefinitions::JobqStatusType::UNKNOWN)
    , payload()
    , chunkCount(0)
    , resultSize(0)
    , resultChecksum(0)
{
    // NETCOM_STUB
}

uint64_t ResultMessage::getJobId() const
{
    // NETCOM_STUB
    return 0;
}

uint32_t ResultMessage::getAttempt() const
{
    // NETCOM_STUB
    return 0;
}

JobqDefinitions::JobqStatusType ResultMessage::getJobqStatusType() const
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

const std::vector<uint8_t> &ResultMessage::getPayload() const
{
    // NETCOM_STUB
    return this->payload;
}

uint64_t ResultMessage::getChunkCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t ResultMessage::getResultSize() const
{
    // NETCOM_STUB
    return 0;
}

uint32_t ResultMessage::getResultChecksum() const
{
    // NETCOM_STUB
    return 0;
}

FailedMessage::FailedMessage(const uint64_t jobId,
                             const JobqDefinitions::JobqStatusType jobqStatusType,
                             const uint32_t attemptCount,
                             const std::string_view reasonText)
    : GenericMessage()
    , jobId(jobId)
    , jobqStatusType(jobqStatusType)
    , attemptCount(attemptCount)
    , reasonText(reasonText)
{
    // NETCOM_STUB
}

FailedMessage::FailedMessage([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : GenericMessage()
    , jobId(0)
    , jobqStatusType(JobqDefinitions::JobqStatusType::UNKNOWN)
    , attemptCount(0)
    , reasonText()
{
    // NETCOM_STUB
}

uint64_t FailedMessage::getJobId() const
{
    // NETCOM_STUB
    return 0;
}

JobqDefinitions::JobqStatusType FailedMessage::getJobqStatusType() const
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

uint32_t FailedMessage::getAttemptCount() const
{
    // NETCOM_STUB
    return 0;
}

std::string FailedMessage::getReasonText() const
{
    // NETCOM_STUB
    return std::string();
}

DisconnectMessage::DisconnectMessage(const JobqDefinitions::JobqStatusType jobqStatusType,
                                     const std::string_view reasonText)
    : GenericMessage()
    , jobqStatusType(jobqStatusType)
    , reasonText(reasonText)
{
    // NETCOM_STUB
}

DisconnectMessage::DisconnectMessage([[maybe_unused]] const uint8_t *data,
                                     [[maybe_unused]] const size_t size)
    : GenericMessage()
    , jobqStatusType(JobqDefinitions::JobqStatusType::UNKNOWN)
    , reasonText()
{
    // NETCOM_STUB
}

JobqDefinitions::JobqStatusType DisconnectMessage::getJobqStatusType() const
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

std::string DisconnectMessage::getReasonText() const
{
    // NETCOM_STUB
    return std::string();
}

ChunkMessage::ChunkMessage(const uint64_t jobId,
                           const uint32_t attempt,
                           const uint64_t chunkIndex,
                           const uint64_t chunkCount)
    : GenericMessage()
    , jobId(jobId)
    , attempt(attempt)
    , chunkIndex(chunkIndex)
    , chunkCount(chunkCount)
{
    // NETCOM_STUB
}

ChunkMessage::ChunkMessage([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : GenericMessage()
    , jobId(0)
    , attempt(0)
    , chunkIndex(0)
    , chunkCount(0)
{
    // NETCOM_STUB
}

uint64_t ChunkMessage::getJobId() const
{
    // NETCOM_STUB
    return 0;
}

uint32_t ChunkMessage::getAttempt() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t ChunkMessage::getChunkIndex() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t ChunkMessage::getChunkCount() const
{
    // NETCOM_STUB
    return 0;
}

CreditMessage::CreditMessage(const uint64_t jobId, const uint32_t attempt, const uint32_t credit)
    : GenericMessage()
    , jobId(jobId)
    , attempt(attempt)
    , credit(credit)
{
    // NETCOM_STUB
}

CreditMessage::CreditMessage([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : GenericMessage()
    , jobId(0)
    , attempt(0)
    , credit(0)
{
    // NETCOM_STUB
}

uint64_t CreditMessage::getJobId() const
{
    // NETCOM_STUB
    return 0;
}

uint32_t CreditMessage::getAttempt() const
{
    // NETCOM_STUB
    return 0;
}

uint32_t CreditMessage::getCredit() const
{
    // NETCOM_STUB
    return 0;
}

StatisticsMessage::StatisticsMessage(
    const std::string_view brokerName,
    const JobqDefinitions::PairStateType pairStateType,
    const bool draining,
    const std::vector<ControlMessages::ControlStatistic> &controlStatistics,
    const std::vector<ServiceStatistic> &serviceStatistics)
    : GenericMessage()
    , brokerName(brokerName)
    , pairStateType(pairStateType)
    , draining(draining)
    , controlStatistics(controlStatistics)
    , serviceStatistics(serviceStatistics)
{
    // NETCOM_STUB
}

StatisticsMessage::StatisticsMessage([[maybe_unused]] const uint8_t *data,
                                     [[maybe_unused]] const size_t size)
    : GenericMessage()
    , brokerName()
    , pairStateType(JobqDefinitions::PairStateType::UNKNOWN)
    , draining(false)
    , controlStatistics()
    , serviceStatistics()
{
    // NETCOM_STUB
}

std::string StatisticsMessage::getBrokerName() const
{
    // NETCOM_STUB
    return std::string();
}

JobqDefinitions::PairStateType StatisticsMessage::getPairStateType() const
{
    // NETCOM_STUB
    return JobqDefinitions::PairStateType::UNKNOWN;
}

bool StatisticsMessage::getDraining() const
{
    // NETCOM_STUB
    return false;
}

const std::vector<ControlMessages::ControlStatistic> &StatisticsMessage::getControlStatistics() const
{
    // NETCOM_STUB
    return this->controlStatistics;
}

const std::vector<ServiceStatistic> &StatisticsMessage::getServiceStatistics() const
{
    // NETCOM_STUB
    return this->serviceStatistics;
}

TraceMessage::TraceMessage(const uint64_t jobId,
                           const uint64_t traceId,
                           const JobqDefinitions::JobEventType jobEventType,
                           const std::string_view service,
                           const std::string_view workerName,
                           const uint32_t attempt,
                           const JobqDefinitions::JobqStatusType jobqStatusType)
    : GenericMessage()
    , jobId(jobId)
    , traceId(traceId)
    , jobEventType(jobEventType)
    , service(service)
    , workerName(workerName)
    , attempt(attempt)
    , jobqStatusType(jobqStatusType)
{
    // NETCOM_STUB
}

TraceMessage::TraceMessage([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : GenericMessage()
    , jobId(0)
    , traceId(0)
    , jobEventType(JobqDefinitions::JobEventType::UNKNOWN)
    , service()
    , workerName()
    , attempt(0)
    , jobqStatusType(JobqDefinitions::JobqStatusType::UNKNOWN)
{
    // NETCOM_STUB
}

uint64_t TraceMessage::getJobId() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t TraceMessage::getTraceId() const
{
    // NETCOM_STUB
    return 0;
}

JobqDefinitions::JobEventType TraceMessage::getJobEventType() const
{
    // NETCOM_STUB
    return JobqDefinitions::JobEventType::UNKNOWN;
}

std::string TraceMessage::getService() const
{
    // NETCOM_STUB
    return std::string();
}

std::string TraceMessage::getWorkerName() const
{
    // NETCOM_STUB
    return std::string();
}

uint32_t TraceMessage::getAttempt() const
{
    // NETCOM_STUB
    return 0;
}

JobqDefinitions::JobqStatusType TraceMessage::getJobqStatusType() const
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

PeerStateMessage::PeerStateMessage(const JobqDefinitions::PairStateType pairStateType,
                                   const std::string_view brokerName)
    : GenericMessage()
    , pairStateType(pairStateType)
    , brokerName(brokerName)
{
    // NETCOM_STUB
}

PeerStateMessage::PeerStateMessage([[maybe_unused]] const uint8_t *data,
                                   [[maybe_unused]] const size_t size)
    : GenericMessage()
    , pairStateType(JobqDefinitions::PairStateType::UNKNOWN)
    , brokerName()
{
    // NETCOM_STUB
}

JobqDefinitions::PairStateType PeerStateMessage::getPairStateType() const
{
    // NETCOM_STUB
    return JobqDefinitions::PairStateType::UNKNOWN;
}

std::string PeerStateMessage::getBrokerName() const
{
    // NETCOM_STUB
    return std::string();
}

DeadLetterList::DeadLetterList(const std::vector<DeadLetter> &deadLetters)
    : GenericMessage()
    , deadLetters(deadLetters)
{
    // NETCOM_STUB
}

DeadLetterList::DeadLetterList([[maybe_unused]] const uint8_t *data,
                               [[maybe_unused]] const size_t size)
    : GenericMessage()
    , deadLetters()
{
    // NETCOM_STUB
}

const std::vector<DeadLetter> &DeadLetterList::getDeadLetters() const
{
    // NETCOM_STUB
    return this->deadLetters;
}

} // namespace netcom::JobqMessages
