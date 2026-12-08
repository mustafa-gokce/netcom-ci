#include "../include/IdempotencyTable.h"

namespace netcom::IdempotencyTable {

std::string_view fromIdempotencyStatusType(
    [[maybe_unused]] const IdempotencyStatusType idempotencyStatusType)
{
    // NETCOM_STUB
    return {};
}

IdempotencyStatusType toIdempotencyStatusType(
    [[maybe_unused]] const std::string_view idempotencyStatusType)
{
    // NETCOM_STUB
    return IdempotencyStatusType::UNKNOWN;
}

bool getRequestFingerprint([[maybe_unused]] const uint16_t messageType,
                           [[maybe_unused]] const std::vector<uint8_t> &contentBytes,
                           [[maybe_unused]] std::vector<uint8_t> &fingerprint)
{
    // NETCOM_STUB
    return false;
}

IdempotencyTable::IdempotencyTable(LedgerDatabase::LedgerDatabase &ledgerDatabase,
                                   const std::chrono::milliseconds retention)
    : ledgerDatabase(ledgerDatabase)
    , retention(retention)
    , replayedCount(0)
    , conflictCount(0)
{
    // NETCOM_STUB
}

IdempotencyTable::~IdempotencyTable() {}

IdempotencyStatusType IdempotencyTable::check(
    [[maybe_unused]] const std::string &scope,
    [[maybe_unused]] const std::vector<uint8_t> &requestKey,
    [[maybe_unused]] const std::vector<uint8_t> &fingerprint,
    [[maybe_unused]] uint16_t &messageType,
    [[maybe_unused]] std::vector<uint8_t> &responseBody,
    [[maybe_unused]] uint64_t &entryId)
{
    // NETCOM_STUB
    [[maybe_unused]] const LedgerDatabase::LedgerDatabase &stubDatabase = this->ledgerDatabase;
    return IdempotencyStatusType::UNKNOWN;
}

bool IdempotencyTable::remember([[maybe_unused]] const std::string &scope,
                                [[maybe_unused]] const std::vector<uint8_t> &requestKey,
                                [[maybe_unused]] const std::vector<uint8_t> &fingerprint,
                                [[maybe_unused]] const uint16_t messageType,
                                [[maybe_unused]] const std::vector<uint8_t> &responseBody,
                                [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return false;
}

bool IdempotencyTable::prune([[maybe_unused]] const std::chrono::milliseconds currentWallTime,
                             [[maybe_unused]] uint64_t &prunedCount)
{
    // NETCOM_STUB
    return false;
}

std::chrono::milliseconds IdempotencyTable::getRetention() const
{
    // expose the retention
    return this->retention;
}

uint64_t IdempotencyTable::getReplayedCount() const
{
    // expose the counter
    return this->replayedCount;
}

uint64_t IdempotencyTable::getConflictCount() const
{
    // expose the counter
    return this->conflictCount;
}

} // namespace netcom::IdempotencyTable
