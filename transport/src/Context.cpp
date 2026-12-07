#include "../include/Context.h"

#include "../../core/include/Settings.h"

namespace netcom::Context {

Context::Context()
    : Context(Settings::IO_THREAD_COUNT, Settings::MAXIMUM_SOCKET_COUNT)
{
    // NETCOM_STUB
}

Context::Context(const int ioThreadCount, const int maximumSocketCount)
    : ioThreadCount(ioThreadCount)
    , maximumSocketCount(maximumSocketCount)
    , context()
    , configured(false)
    , shutDown(false)
{
    // NETCOM_STUB
}

Context::~Context()
{
    // NETCOM_STUB
}

void Context::shutdown()
{
    // NETCOM_STUB
}

bool Context::getConfigured() const
{
    // NETCOM_STUB
    return false;
}

bool Context::getShutDown() const
{
    // NETCOM_STUB
    return false;
}

int Context::getIoThreadCount() const
{
    // NETCOM_STUB
    return 0;
}

int Context::getMaximumSocketCount() const
{
    // NETCOM_STUB
    return 0;
}

zmq::context_t &Context::getContext()
{
    // NETCOM_STUB
    return this->context;
}

} // namespace netcom::Context
