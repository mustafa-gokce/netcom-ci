#include "../include/ClearingService.h"

#include "../include/LedgerSettings.h"

namespace netcom::ClearingService {

ClearingService::ClearingService(Context::Context &context,
                                 const Clock::Clock &clock,
                                 const ClearingServiceOptions &clearingServiceOptions)
    : GenericWorker::GenericWorker(context, clock, "clearing")
    , clearingServiceOptions(clearingServiceOptions)
    , shardMap(LedgerSettings::SHARD_MAP_SEED, LedgerSettings::SHARD_VIRTUAL_NODE_COUNT)
    , sessionTable()
    , zapHandler()
    , routerServer()
    , shardCollectors()
    , shardClients()
    , sagaJournal()
    , openSagas()
    , endedSagas()
    , sagaIds()
    , waitingRequests()
    , stepSagaIds()
    , nextSagaId(0)
    , endpointMutex()
    , boundEndpoint()
    , openSagaCount(0)
    , resumedCount(0)
    , settledCount(0)
    , failedCount(0)
    , stuckCount(0)
{
    // NETCOM_STUB
}

ClearingService::~ClearingService()
{
    // the thread uses the members of this class, so it must end before they are destroyed
    this->stop();
}

Definitions::MessageStatusType ClearingService::onReceivedRequest(
    [[maybe_unused]] const netcom::ServerHandler::PeerRequest &peerRequest,
    [[maybe_unused]] std::vector<uint8_t> &response)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

std::string ClearingService::getEndpoint() const
{
    // NETCOM_STUB
    return {};
}

uint64_t ClearingService::getOpenSagaCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t ClearingService::getResumedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t ClearingService::getSettledCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t ClearingService::getFailedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t ClearingService::getStuckCount() const
{
    // NETCOM_STUB
    return 0;
}

bool ClearingService::openSockets([[maybe_unused]] Reactor::Reactor &reactor)
{
    // NETCOM_STUB
    [[maybe_unused]] const uint64_t stubSagaId = this->nextSagaId;
    return false;
}

void ClearingService::closeSockets()
{
    // NETCOM_STUB
}

void ClearingService::onReceivedMessage([[maybe_unused]] const size_t socketIndex,
                                        [[maybe_unused]] std::vector<zmq::message_t> &frames)
{
    // NETCOM_STUB
}

void ClearingService::maintain([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
}

} // namespace netcom::ClearingService
