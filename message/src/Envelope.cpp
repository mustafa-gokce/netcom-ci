#include "../include/Envelope.h"

#include "../../core/include/Definitions.h"

namespace netcom::Envelope {

Envelope::Envelope()
    : version(0)
    , messageType(0)
    , requestId(0)
    , sentTime(std::chrono::milliseconds::zero())
    , body()
    , bytes()
    , messageStatusType(Definitions::MessageStatusType::UNKNOWN)
{
    // NETCOM_STUB
}

Envelope::Envelope(const uint16_t messageType,
                   const uint64_t requestId,
                   const std::chrono::milliseconds sentTime,
                   const std::vector<uint8_t> &body)
    : version(Definitions::PROTOCOL_VERSION)
    , messageType(messageType)
    , requestId(requestId)
    , sentTime(sentTime)
    , body(body)
    , bytes()
    , messageStatusType(Definitions::MessageStatusType::UNKNOWN)
{
    // NETCOM_STUB
}

Envelope::Envelope([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : Envelope()
{
    // NETCOM_STUB
}

uint8_t Envelope::getVersion() const
{
    // NETCOM_STUB
    return 0;
}

uint16_t Envelope::getMessageType() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Envelope::getRequestId() const
{
    // NETCOM_STUB
    return 0;
}

std::chrono::milliseconds Envelope::getSentTime() const
{
    // NETCOM_STUB
    return std::chrono::milliseconds::zero();
}

const std::vector<uint8_t> &Envelope::getBody() const
{
    // NETCOM_STUB
    return this->body;
}

const std::vector<uint8_t> &Envelope::getBytes() const
{
    // NETCOM_STUB
    return this->bytes;
}

Definitions::MessageStatusType Envelope::getMessageStatusType() const
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

bool Envelope::getValid() const
{
    // NETCOM_STUB
    return false;
}

Definitions::MessageStatusType readEnvelope([[maybe_unused]] const uint8_t *data,
                                            [[maybe_unused]] const size_t size,
                                            [[maybe_unused]] Envelope &envelope)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

} // namespace netcom::Envelope
