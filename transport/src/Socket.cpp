#include "../include/Socket.h"

namespace netcom::Socket {

std::string getMessageProperty([[maybe_unused]] const zmq::message_t &frame,
                               [[maybe_unused]] const std::string_view property)
{
    // NETCOM_STUB
    return std::string();
}

Socket::Socket(Context::Context &context,
               const Definitions::SocketType socketType,
               const std::string_view name)
    : context(context)
    , socketType(socketType)
    , name(name)
    , socket(nullptr)
    , ownerThreadId()
    , incomingMessageCounter(0)
    , outgoingMessageCounter(0)
{
    // NETCOM_STUB
}

Socket::~Socket()
{
    // NETCOM_STUB
}

Definitions::SocketStatusType Socket::open(
    [[maybe_unused]] const SocketOptions::SocketOptions &socketOptions)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Socket::bind([[maybe_unused]] const std::string &endpoint)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Socket::connect([[maybe_unused]] const std::string &endpoint)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Socket::unbind([[maybe_unused]] const std::string &endpoint)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Socket::disconnect([[maybe_unused]] const std::string &endpoint)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Socket::subscribe([[maybe_unused]] const std::string_view prefix)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Socket::unsubscribe([[maybe_unused]] const std::string_view prefix)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Socket::send([[maybe_unused]] std::vector<zmq::message_t> &frames,
                                           [[maybe_unused]] const bool nonBlocking)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

Definitions::SocketStatusType Socket::receive([[maybe_unused]] std::vector<zmq::message_t> &frames,
                                              [[maybe_unused]] const bool nonBlocking)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

void Socket::close()
{
    // NETCOM_STUB
}

bool Socket::getOpened() const
{
    // NETCOM_STUB
    return false;
}

Definitions::SocketType Socket::getSocketType() const
{
    // NETCOM_STUB
    return Definitions::SocketType::UNKNOWN;
}

std::string Socket::getName() const
{
    // NETCOM_STUB
    return std::string();
}

std::string Socket::getLastEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

void *Socket::getHandle() const
{
    // NETCOM_STUB
    return nullptr;
}

uint64_t Socket::getIncomingMessageCounter() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t Socket::getOutgoingMessageCounter() const
{
    // NETCOM_STUB
    return 0;
}

bool Socket::getCalledInOwnerThread() const
{
    // NETCOM_STUB
    return false;
}

Definitions::SocketStatusType Socket::applyOptions(
    [[maybe_unused]] const SocketOptions::SocketOptions &socketOptions)
{
    // NETCOM_STUB
    return Definitions::SocketStatusType::UNKNOWN;
}

} // namespace netcom::Socket
