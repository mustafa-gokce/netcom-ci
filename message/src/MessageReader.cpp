#include "../include/MessageReader.h"

namespace netcom::MessageReader {

bool readUint8([[maybe_unused]] const msgpack::object &object, [[maybe_unused]] uint8_t &value)
{
    // NETCOM_STUB
    return false;
}

bool readUint16([[maybe_unused]] const msgpack::object &object, [[maybe_unused]] uint16_t &value)
{
    // NETCOM_STUB
    return false;
}

bool readUint32([[maybe_unused]] const msgpack::object &object, [[maybe_unused]] uint32_t &value)
{
    // NETCOM_STUB
    return false;
}

bool readUint64([[maybe_unused]] const msgpack::object &object, [[maybe_unused]] uint64_t &value)
{
    // NETCOM_STUB
    return false;
}

bool readInt64([[maybe_unused]] const msgpack::object &object, [[maybe_unused]] int64_t &value)
{
    // NETCOM_STUB
    return false;
}

bool readBool([[maybe_unused]] const msgpack::object &object, [[maybe_unused]] bool &value)
{
    // NETCOM_STUB
    return false;
}

bool readDouble([[maybe_unused]] const msgpack::object &object, [[maybe_unused]] double &value)
{
    // NETCOM_STUB
    return false;
}

bool readString([[maybe_unused]] const msgpack::object &object,
                [[maybe_unused]] const size_t maximumSize,
                [[maybe_unused]] std::string &value)
{
    // NETCOM_STUB
    return false;
}

bool readBinary([[maybe_unused]] const msgpack::object &object,
                [[maybe_unused]] const size_t maximumSize,
                [[maybe_unused]] std::vector<uint8_t> &value)
{
    // NETCOM_STUB
    return false;
}

bool readArray([[maybe_unused]] const msgpack::object &object,
               [[maybe_unused]] const size_t fieldCount,
               [[maybe_unused]] std::vector<msgpack::object> &elements)
{
    // NETCOM_STUB
    return false;
}

bool readMap([[maybe_unused]] const msgpack::object &object,
             [[maybe_unused]] std::vector<msgpack::object_kv> &pairs)
{
    // NETCOM_STUB
    return false;
}

bool readTimestamp([[maybe_unused]] const msgpack::object &object,
                   [[maybe_unused]] std::chrono::milliseconds &wallTime)
{
    // NETCOM_STUB
    return false;
}

bool readExtension([[maybe_unused]] const msgpack::object &object,
                   [[maybe_unused]] const int8_t extensionType,
                   [[maybe_unused]] std::vector<uint8_t> &value)
{
    // NETCOM_STUB
    return false;
}

MessageReader::MessageReader()
    : MessageReader(MessageInspector::MessageLimits())
{
    // NETCOM_STUB
}

MessageReader::MessageReader(const MessageInspector::MessageLimits &messageLimits)
    : messageLimits(messageLimits)
    , objectHandle()
    , opened(false)
{
    // NETCOM_STUB
}

MessageReader::~MessageReader()
{
    // NETCOM_STUB
}

Definitions::MessageStatusType MessageReader::open([[maybe_unused]] const uint8_t *data,
                                                   [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

void MessageReader::close()
{
    // NETCOM_STUB
}

const msgpack::object &MessageReader::getObject() const
{
    // NETCOM_STUB
    return this->objectHandle.get();
}

bool MessageReader::getOpened() const
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::MessageReader
