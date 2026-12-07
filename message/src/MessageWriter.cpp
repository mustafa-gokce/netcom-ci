#include "../include/MessageWriter.h"

namespace netcom::MessageWriter {

MessageWriter::MessageWriter()
    : MessageWriter(MessageInspector::MessageLimits())
{
    // NETCOM_STUB
}

MessageWriter::MessageWriter(const MessageInspector::MessageLimits &messageLimits)
    : messageLimits(messageLimits)
    , buffer()
    , packer(this->buffer)
    , valid(true)
{
    // NETCOM_STUB
}

MessageWriter::~MessageWriter()
{
    // NETCOM_STUB
}

void MessageWriter::writeArray([[maybe_unused]] const uint32_t size)
{
    // NETCOM_STUB
}

void MessageWriter::writeMap([[maybe_unused]] const uint32_t size)
{
    // NETCOM_STUB
}

void MessageWriter::writeNil()
{
    // NETCOM_STUB
}

void MessageWriter::writeBool([[maybe_unused]] const bool value)
{
    // NETCOM_STUB
}

void MessageWriter::writeUint([[maybe_unused]] const uint64_t value)
{
    // NETCOM_STUB
}

void MessageWriter::writeInt([[maybe_unused]] const int64_t value)
{
    // NETCOM_STUB
}

void MessageWriter::writeDouble([[maybe_unused]] const double value)
{
    // NETCOM_STUB
}

void MessageWriter::writeString([[maybe_unused]] const std::string_view value)
{
    // NETCOM_STUB
}

void MessageWriter::writeBinary([[maybe_unused]] const uint8_t *data,
                                [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
}

void MessageWriter::writeTimestamp([[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
}

void MessageWriter::writeExtension([[maybe_unused]] const int8_t extensionType,
                                   [[maybe_unused]] const uint8_t *data,
                                   [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
}

void MessageWriter::clear()
{
    // NETCOM_STUB
}

bool MessageWriter::getValid() const
{
    // NETCOM_STUB
    return false;
}

std::vector<uint8_t> MessageWriter::getBytes() const
{
    // NETCOM_STUB
    return std::vector<uint8_t>();
}

const uint8_t *MessageWriter::getData() const
{
    // NETCOM_STUB
    return nullptr;
}

size_t MessageWriter::getSize() const
{
    // NETCOM_STUB
    return 0;
}

bool MessageWriter::getSizeAllowed([[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::MessageWriter
