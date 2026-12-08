#include "../include/SessionTable.h"

namespace netcom::SessionTable {

SessionTable::SessionTable(const Clock::Clock &clock,
                           const std::vector<uint8_t> &sessionKey,
                           const std::chrono::milliseconds lifetime)
    : sessionMutex()
    , clock(clock)
    , tokenAuthority(clock, sessionKey, lifetime)
    , loginFailureStates()
    , issuedCount(0)
    , failureCount(0)
{
    // NETCOM_STUB
}

SessionTable::~SessionTable() {}

LedgerDefinitions::LedgerStatusType SessionTable::checkLogin(
    [[maybe_unused]] const std::string &userName)
{
    // NETCOM_STUB
    [[maybe_unused]] const Clock::Clock &stubClock = this->clock;
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType SessionTable::completeLogin(
    [[maybe_unused]] const std::string &userName,
    [[maybe_unused]] const bool passwordValid,
    [[maybe_unused]] const std::vector<uint8_t> &binding,
    [[maybe_unused]] std::vector<uint8_t> &token,
    [[maybe_unused]] std::chrono::milliseconds &expiryTime)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType SessionTable::verify(
    [[maybe_unused]] const std::vector<uint8_t> &token,
    [[maybe_unused]] const std::vector<uint8_t> &binding,
    [[maybe_unused]] std::string &userName) const
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

void SessionTable::prune()
{
    // NETCOM_STUB
}

size_t SessionTable::getLockedUserCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t SessionTable::getIssuedCount() const
{
    // read the counter under the lock of the table
    const std::lock_guard<std::mutex> locker(this->sessionMutex);
    return this->issuedCount;
}

uint64_t SessionTable::getFailureCount() const
{
    // read the counter under the lock of the table
    const std::lock_guard<std::mutex> locker(this->sessionMutex);
    return this->failureCount;
}

} // namespace netcom::SessionTable
