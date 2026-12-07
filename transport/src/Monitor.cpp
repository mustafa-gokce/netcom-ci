#include "../include/Monitor.h"

#include <string>

#include "../../core/include/Endpoint.h"

namespace netcom::Monitor {

bool readSocketEvent([[maybe_unused]] const std::vector<zmq::message_t> &frames,
                     [[maybe_unused]] MonitorHandler::SocketEvent &socketEvent)
{
    // NETCOM_STUB
    return false;
}

Monitor::Monitor(Context::Context &context,
                 MonitorHandler::MonitorHandler &monitorHandler,
                 const std::string_view name)
    : monitorHandler(monitorHandler)
    , endpoint(Endpoint::getInprocEndpoint(std::string(name) + ".monitor"))
    , eventSocket(context, Definitions::SocketType::PAIR, name)
    , monitoredHandle(nullptr)
    , socketEventCounter(0)
{
    // NETCOM_STUB
}

Monitor::~Monitor()
{
    // NETCOM_STUB
}

bool Monitor::open([[maybe_unused]] Socket::Socket &socket,
                   [[maybe_unused]] const uint16_t eventMask)
{
    // NETCOM_STUB
    return false;
}

bool Monitor::onReceivedMessage([[maybe_unused]] const std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
    return false;
}

void Monitor::close()
{
    // NETCOM_STUB
}

Socket::Socket &Monitor::getSocket()
{
    // NETCOM_STUB
    return this->eventSocket;
}

std::string Monitor::getEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

uint64_t Monitor::getSocketEventCounter() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::Monitor
