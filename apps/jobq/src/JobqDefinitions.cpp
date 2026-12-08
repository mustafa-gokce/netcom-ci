#include "../include/JobqDefinitions.h"

namespace netcom::JobqDefinitions {

uint16_t fromMessageType([[maybe_unused]] const MessageType messageType)
{
    // NETCOM_STUB
    return 0;
}

MessageType toMessageType([[maybe_unused]] const uint16_t messageType)
{
    // NETCOM_STUB
    return MessageType::UNKNOWN;
}

std::string_view fromHeaderKey([[maybe_unused]] const HeaderKey headerKey)
{
    // NETCOM_STUB
    return {};
}

HeaderKey toHeaderKey([[maybe_unused]] const std::string_view headerKey)
{
    // NETCOM_STUB
    return HeaderKey::UNKNOWN;
}

uint8_t fromPriorityType([[maybe_unused]] const PriorityType priorityType)
{
    // NETCOM_STUB
    return 0;
}

PriorityType toPriorityType([[maybe_unused]] const uint8_t priorityType)
{
    // NETCOM_STUB
    return PriorityType::UNKNOWN;
}

std::string_view fromJobStateType([[maybe_unused]] const JobStateType jobStateType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

JobStateType toJobStateType([[maybe_unused]] const std::string_view jobStateType)
{
    // NETCOM_STUB
    return JobStateType::UNKNOWN;
}

uint8_t fromJobqStatusType([[maybe_unused]] const JobqStatusType jobqStatusType)
{
    // NETCOM_STUB
    return 0;
}

JobqStatusType toJobqStatusType([[maybe_unused]] const uint8_t jobqStatusType)
{
    // NETCOM_STUB
    return JobqStatusType::UNKNOWN;
}

uint8_t fromPairStateType([[maybe_unused]] const PairStateType pairStateType)
{
    // NETCOM_STUB
    return 0;
}

PairStateType toPairStateType([[maybe_unused]] const uint8_t pairStateType)
{
    // NETCOM_STUB
    return PairStateType::UNKNOWN;
}

uint8_t fromJobEventType([[maybe_unused]] const JobEventType jobEventType)
{
    // NETCOM_STUB
    return 0;
}

JobEventType toJobEventType([[maybe_unused]] const uint8_t jobEventType)
{
    // NETCOM_STUB
    return JobEventType::UNKNOWN;
}

std::string_view fromWorkerStateType([[maybe_unused]] const WorkerStateType workerStateType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

WorkerStateType toWorkerStateType([[maybe_unused]] const std::string_view workerStateType)
{
    // NETCOM_STUB
    return WorkerStateType::UNKNOWN;
}

std::string_view getMessageTypeText([[maybe_unused]] const MessageType messageType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

std::string_view getJobqStatusTypeText([[maybe_unused]] const JobqStatusType jobqStatusType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

std::string_view getJobEventTypeText([[maybe_unused]] const JobEventType jobEventType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

std::string_view getPairStateTypeText([[maybe_unused]] const PairStateType pairStateType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

bool isJobqMessageType([[maybe_unused]] const uint16_t messageType)
{
    // NETCOM_STUB
    return false;
}

bool isInternalService([[maybe_unused]] const std::string_view service)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::JobqDefinitions
