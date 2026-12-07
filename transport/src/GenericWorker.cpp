#include "../include/GenericWorker.h"

#include <string>

#include "../../core/include/Endpoint.h"

namespace netcom::GenericWorker {

GenericWorker::GenericWorker(Context::Context &context,
                             const Clock::Clock &clock,
                             const std::string_view name)
    : context(context)
    , clock(clock)
    , name(name)
    , ownerPipe(context, Endpoint::getInprocEndpoint(std::string(name) + ".pipe"), true)
    , workerPipe(context, Endpoint::getInprocEndpoint(std::string(name) + ".pipe"), false)
    , workerThread(nullptr)
    , running(false)
    , startMutex()
    , startCondition()
    , startReported(false)
    , started(false)
{
    // NETCOM_STUB
}

GenericWorker::~GenericWorker()
{
    // NETCOM_STUB
}

bool GenericWorker::start()
{
    // NETCOM_STUB
    return false;
}

void GenericWorker::stop()
{
    // NETCOM_STUB
}

bool GenericWorker::getRunning() const
{
    // NETCOM_STUB
    return false;
}

std::string GenericWorker::getName() const
{
    // NETCOM_STUB
    return std::string();
}

void GenericWorker::runLoop([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
}

void GenericWorker::cleanUp()
{
    // NETCOM_STUB
}

Context::Context &GenericWorker::getContext() const
{
    // NETCOM_STUB
    return this->context;
}

const Clock::Clock &GenericWorker::getClock() const
{
    // NETCOM_STUB
    return this->clock;
}

void GenericWorker::runThread()
{
    // NETCOM_STUB
}

void GenericWorker::setStarted([[maybe_unused]] const bool started)
{
    // NETCOM_STUB
}

} // namespace netcom::GenericWorker
