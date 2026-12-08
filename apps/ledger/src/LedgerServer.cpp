#include "../include/LedgerServer.h"

namespace netcom::LedgerServer {

LedgerServer::LedgerServer(Context::Context &context,
                           const Clock::Clock &clock,
                           const LedgerServerOptions &ledgerServerOptions)
    : context(context)
    , clock(clock)
    , ledgerServerOptions(ledgerServerOptions)
    , ledgerWorker()
    , zapHandler()
    , workerPool()
    , auditPublisher()
{
    // NETCOM_STUB
}

LedgerServer::~LedgerServer() {}

bool LedgerServer::open()
{
    // NETCOM_STUB
    [[maybe_unused]] const Context::Context &stubContext = this->context;
    [[maybe_unused]] const Clock::Clock &stubClock = this->clock;
    return false;
}

void LedgerServer::close()
{
    // NETCOM_STUB
}

void LedgerServer::maintain()
{
    // NETCOM_STUB
}

std::string LedgerServer::getEndpoint() const
{
    // NETCOM_STUB
    return {};
}

std::string LedgerServer::getAuditEndpoint() const
{
    // NETCOM_STUB
    return {};
}

std::string LedgerServer::getShardName() const
{
    // NETCOM_STUB
    return {};
}

std::vector<ControlMessages::ControlStatistic> LedgerServer::getControlStatistics() const
{
    // NETCOM_STUB
    return {};
}

const LedgerWorker::LedgerWorker &LedgerServer::getLedgerWorker() const
{
    // NETCOM_STUB
    return *this->ledgerWorker;
}

uint64_t LedgerServer::getAllowedCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t LedgerServer::getDeniedCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::LedgerServer
