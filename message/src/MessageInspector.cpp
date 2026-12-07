#include "../include/MessageInspector.h"

namespace netcom::MessageInspector {

bool peekType([[maybe_unused]] const uint8_t *data,
              [[maybe_unused]] const size_t size,
              [[maybe_unused]] msgpack::type::object_type &objectType)
{
    // NETCOM_STUB
    return false;
}

Definitions::MessageStatusType getMessageText([[maybe_unused]] const uint8_t *data,
                                              [[maybe_unused]] const size_t size,
                                              [[maybe_unused]] std::string &text)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

MessageInspector::MessageInspector()
    : MessageInspector(MessageLimits())
{
    // NETCOM_STUB
}

MessageInspector::MessageInspector(const MessageLimits &messageLimits)
    : messageLimits(messageLimits)
    , messageStatusType(Definitions::MessageStatusType::UNKNOWN)
    , messageSize(0)
    , nodeCount(0)
    , depth(0)
    , nestingDepth(0)
    , parsedSize(0)
{
    // NETCOM_STUB
}

MessageInspector::~MessageInspector()
{
    // NETCOM_STUB
}

Definitions::MessageStatusType MessageInspector::inspect([[maybe_unused]] const uint8_t *data,
                                                         [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

size_t MessageInspector::getNodeCount() const
{
    // NETCOM_STUB
    return 0;
}

size_t MessageInspector::getNestingDepth() const
{
    // NETCOM_STUB
    return 0;
}

size_t MessageInspector::getParsedSize() const
{
    // NETCOM_STUB
    return 0;
}

bool MessageInspector::visit_nil()
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::visit_boolean([[maybe_unused]] const bool value)
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::visit_positive_integer([[maybe_unused]] const uint64_t value)
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::visit_negative_integer([[maybe_unused]] const int64_t value)
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::visit_float32([[maybe_unused]] const float value)
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::visit_float64([[maybe_unused]] const double value)
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::visit_str([[maybe_unused]] const char *value,
                                 [[maybe_unused]] const uint32_t size)
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::visit_bin([[maybe_unused]] const char *value,
                                 [[maybe_unused]] const uint32_t size)
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::visit_ext([[maybe_unused]] const char *value,
                                 [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::start_array([[maybe_unused]] const uint32_t size)
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::end_array()
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::start_map([[maybe_unused]] const uint32_t size)
{
    // NETCOM_STUB
    return false;
}

bool MessageInspector::end_map()
{
    // NETCOM_STUB
    return false;
}

void MessageInspector::parse_error([[maybe_unused]] const size_t parsedOffset,
                                   [[maybe_unused]] const size_t errorOffset)
{
    // NETCOM_STUB
}

void MessageInspector::insufficient_bytes([[maybe_unused]] const size_t parsedOffset,
                                          [[maybe_unused]] const size_t errorOffset)
{
    // NETCOM_STUB
}

bool MessageInspector::addNodes([[maybe_unused]] const size_t nodeCount)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::MessageInspector
