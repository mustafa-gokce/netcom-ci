#include "../include/ControlMessages.h"

namespace netcom::ControlMessages {

uint8_t fromControlCommandType([[maybe_unused]] const ControlCommandType controlCommandType)
{
    // NETCOM_STUB
    return 0;
}

ControlCommandType toControlCommandType([[maybe_unused]] const uint8_t controlCommandType)
{
    // NETCOM_STUB
    return ControlCommandType::UNKNOWN;
}

std::string_view getControlCommandTypeText(
    [[maybe_unused]] const ControlCommandType controlCommandType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

GenericMessage::GenericMessage()
    : bytes()
    , messageStatusType(Definitions::MessageStatusType::UNKNOWN)
{
    // NETCOM_STUB
}

const std::vector<uint8_t> &GenericMessage::getBytes() const
{
    // NETCOM_STUB
    return this->bytes;
}

Definitions::MessageStatusType GenericMessage::getMessageStatusType() const
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

bool GenericMessage::getValid() const
{
    // NETCOM_STUB
    return false;
}

HeartbeatMessage::HeartbeatMessage(const std::string_view name, const uint64_t heartbeatCounter)
    : GenericMessage()
    , name(name)
    , heartbeatCounter(heartbeatCounter)
{
    // NETCOM_STUB
}

HeartbeatMessage::HeartbeatMessage([[maybe_unused]] const uint8_t *data,
                                   [[maybe_unused]] const size_t size)
    : GenericMessage()
    , name()
    , heartbeatCounter(0)
{
    // NETCOM_STUB
}

std::string HeartbeatMessage::getName() const
{
    // NETCOM_STUB
    return std::string();
}

uint64_t HeartbeatMessage::getHeartbeatCounter() const
{
    // NETCOM_STUB
    return 0;
}

ErrorResponse::ErrorResponse(const Definitions::MessageStatusType refusedMessageStatusType,
                             const uint64_t requestId)
    : GenericMessage()
    , refusedMessageStatusType(refusedMessageStatusType)
    , requestId(requestId)
{
    // NETCOM_STUB
}

ErrorResponse::ErrorResponse([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : GenericMessage()
    , refusedMessageStatusType(Definitions::MessageStatusType::UNKNOWN)
    , requestId(0)
{
    // NETCOM_STUB
}

Definitions::MessageStatusType ErrorResponse::getRefusedMessageStatusType() const
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

uint64_t ErrorResponse::getRequestId() const
{
    // NETCOM_STUB
    return 0;
}

ControlRequest::ControlRequest(const ControlCommandType controlCommandType)
    : GenericMessage()
    , controlCommandType(controlCommandType)
{
    // NETCOM_STUB
}

ControlRequest::ControlRequest([[maybe_unused]] const uint8_t *data,
                               [[maybe_unused]] const size_t size)
    : GenericMessage()
    , controlCommandType(ControlCommandType::UNKNOWN)
{
    // NETCOM_STUB
}

ControlCommandType ControlRequest::getControlCommandType() const
{
    // NETCOM_STUB
    return ControlCommandType::UNKNOWN;
}

ControlResponse::ControlResponse()
    : GenericMessage()
    , controlCommandType(ControlCommandType::UNKNOWN)
    , statusText()
    , controlStatistics()
{
    // NETCOM_STUB
}

ControlResponse::ControlResponse(const ControlCommandType controlCommandType,
                                 const std::string_view statusText,
                                 const std::vector<ControlStatistic> &controlStatistics)
    : GenericMessage()
    , controlCommandType(controlCommandType)
    , statusText(statusText)
    , controlStatistics(controlStatistics)
{
    // NETCOM_STUB
}

ControlResponse::ControlResponse([[maybe_unused]] const uint8_t *data,
                                 [[maybe_unused]] const size_t size)
    : ControlResponse()
{
    // NETCOM_STUB
}

ControlCommandType ControlResponse::getControlCommandType() const
{
    // NETCOM_STUB
    return ControlCommandType::UNKNOWN;
}

std::string ControlResponse::getStatusText() const
{
    // NETCOM_STUB
    return std::string();
}

const std::vector<ControlStatistic> &ControlResponse::getControlStatistics() const
{
    // NETCOM_STUB
    return this->controlStatistics;
}

} // namespace netcom::ControlMessages
