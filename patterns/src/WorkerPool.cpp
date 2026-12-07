#include "../include/WorkerPool.h"

#include "../../core/include/Endpoint.h"

namespace netcom::WorkerPool {

PoolWorker::PoolWorker(Context::Context &context,
                       const Clock::Clock &clock,
                       const std::string_view name,
                       ServerHandler::ServerHandler &serverHandler,
                       const std::string &backendEndpoint,
                       const uint32_t credit)
    : GenericWorker::GenericWorker(context, clock, name)
    , serverHandler(serverHandler)
    , backendEndpoint(backendEndpoint)
    , credit(credit)
    , workerSocket(context, Definitions::SocketType::DEALER, name)
{
    // NETCOM_STUB
}

PoolWorker::~PoolWorker()
{
    // NETCOM_STUB
}

bool PoolWorker::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void PoolWorker::closeSockets()
{
    // NETCOM_STUB
}

void PoolWorker::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                   [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void PoolWorker::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

WorkerPool::WorkerPool(Context::Context &context,
                       const Clock::Clock &clock,
                       const std::string_view name,
                       netcom::ServerHandler::ServerHandler &serverHandler,
                       const std::string &frontendEndpoint,
                       const size_t workerCount,
                       const WorkerSelector::SelectionStrategyType selectionStrategyType,
                       const uint32_t seed)
    : GenericWorker::GenericWorker(context, clock, name)
    , serverHandler(serverHandler)
    , frontendEndpoint(frontendEndpoint)
    , backendEndpoint(Endpoint::getInprocEndpoint(std::string(name) + ".backend"))
    , workerCount(workerCount)
    , routerServer(context, clock, *this, name)
    , backendSocket(context, Definitions::SocketType::ROUTER, name)
    , workerSelector(selectionStrategyType, seed)
    , poolWorkers()
    , workerIndexes()
    , workerRoutingIds()
    , queuedRequests()
    , frontendIndex(0)
    , backendIndex(0)
    , counterMutex()
    , boundFrontendEndpoint()
    , answeredCounts()
{
    // NETCOM_STUB
}

WorkerPool::~WorkerPool()
{
    // NETCOM_STUB
}

std::string WorkerPool::getFrontendEndpoint() const
{
    // NETCOM_STUB
    return std::string();
}

std::vector<uint64_t> WorkerPool::getAnsweredCounts() const
{
    // NETCOM_STUB
    return std::vector<uint64_t>();
}

bool WorkerPool::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    return false;
}

void WorkerPool::closeSockets()
{
    // NETCOM_STUB
}

void WorkerPool::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                   [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void WorkerPool::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

Definitions::MessageStatusType WorkerPool::onReceivedRequest(
    [[maybe_unused]] const netcom::ServerHandler::PeerRequest &peerRequest,
    [[maybe_unused]] std::vector<uint8_t> &response)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

void WorkerPool::dispatchRequests()
{
    // NETCOM_STUB
}

} // namespace netcom::WorkerPool
