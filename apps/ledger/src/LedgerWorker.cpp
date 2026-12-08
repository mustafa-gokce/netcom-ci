#include "../include/LedgerWorker.h"

namespace netcom::LedgerWorker {

LedgerWorker::LedgerWorker(const Clock::Clock &clock, const LedgerWorkerOptions &ledgerWorkerOptions)
    : clock(clock)
    , ledgerWorkerOptions(ledgerWorkerOptions)
    , sessionTable()
    , poolMutex()
    , poolCondition()
    , databases()
    , freeDatabases()
    , requestCount(0)
    , postedCount(0)
    , replayedCount(0)
    , staleCount(0)
    , unauthorisedCount(0)
    , malformedCount(0)
    , storageFull(false)
    , lastMaintenanceTime(std::chrono::milliseconds::zero())
    , lastProbeTime(std::chrono::milliseconds::zero())
{
    // NETCOM_STUB
}

LedgerWorker::~LedgerWorker() {}

bool LedgerWorker::open()
{
    // NETCOM_STUB
    [[maybe_unused]] const Clock::Clock &stubClock = this->clock;
    return false;
}

void LedgerWorker::close()
{
    // NETCOM_STUB
}

Definitions::MessageStatusType LedgerWorker::onReceivedRequest(
    [[maybe_unused]] const netcom::ServerHandler::PeerRequest &peerRequest,
    [[maybe_unused]] std::vector<uint8_t> &response)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

void LedgerWorker::maintain()
{
    // NETCOM_STUB
}

std::string LedgerWorker::getShardName() const
{
    // NETCOM_STUB
    return {};
}

uint64_t LedgerWorker::getRequestCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t LedgerWorker::getPostedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t LedgerWorker::getReplayedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t LedgerWorker::getStaleCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t LedgerWorker::getUnauthorisedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t LedgerWorker::getMalformedCount() const
{
    // NETCOM_STUB
    return 0;
}

bool LedgerWorker::getStorageFull() const
{
    // NETCOM_STUB
    return false;
}

LedgerDatabase::LedgerDatabase &LedgerWorker::acquireDatabase()
{
    // NETCOM_STUB
    return *this->databases.front();
}

void LedgerWorker::releaseDatabase([[maybe_unused]] LedgerDatabase::LedgerDatabase &ledgerDatabase)
{
    // NETCOM_STUB
}

} // namespace netcom::LedgerWorker
