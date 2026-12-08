#include "../include/LedgerDatabase.h"

namespace netcom::LedgerDatabase {

std::string_view fromDatabaseStatusType([[maybe_unused]] const DatabaseStatusType databaseStatusType)
{
    // NETCOM_STUB
    return {};
}

DatabaseStatusType toDatabaseStatusType([[maybe_unused]] const std::string_view databaseStatusType)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType getLedgerStatusType(
    [[maybe_unused]] const DatabaseStatusType databaseStatusType)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDatabase::LedgerDatabase(const std::string &path,
                               const std::string &shardName,
                               const LedgerDefinitions::SynchronousType synchronousType,
                               const uint64_t maximumPageCount)
    : path(path)
    , shardName(shardName)
    , synchronousType(synchronousType)
    , maximumPageCount(maximumPageCount)
    , database()
    , preparedStatements()
{
    // NETCOM_STUB
}

LedgerDatabase::~LedgerDatabase() {}

DatabaseStatusType LedgerDatabase::open()
{
    // NETCOM_STUB
    [[maybe_unused]] const LedgerDefinitions::SynchronousType stubSynchronousType
        = this->synchronousType;
    [[maybe_unused]] const uint64_t stubMaximumPageCount = this->maximumPageCount;
    return DatabaseStatusType::UNKNOWN;
}

void LedgerDatabase::close()
{
    // NETCOM_STUB
}

DatabaseStatusType LedgerDatabase::beginTransaction()
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::commitTransaction()
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

void LedgerDatabase::rollbackTransaction()
{
    // NETCOM_STUB
}

DatabaseStatusType LedgerDatabase::loadAccounts(
    [[maybe_unused]] const std::vector<std::string> &accountNames,
    [[maybe_unused]] AccountBook::AccountBook &accountBook)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::loadHold([[maybe_unused]] const std::vector<uint8_t> &holdKey,
                                            [[maybe_unused]] AccountBook::AccountBook &accountBook)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::storeEntry(
    [[maybe_unused]] const AccountBook::BookEntry &bookEntry,
    [[maybe_unused]] const AccountBook::AccountBook &accountBook,
    [[maybe_unused]] const std::string &scope,
    [[maybe_unused]] const std::vector<uint8_t> &requestKey,
    [[maybe_unused]] const std::string &ownerName,
    [[maybe_unused]] const std::chrono::milliseconds wallTime,
    [[maybe_unused]] uint64_t &entryId)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::storeAuditedEntry(
    [[maybe_unused]] const LedgerMessages::AuditEntry &auditEntry,
    [[maybe_unused]] const LedgerMessages::AuditRecord &auditRecord,
    [[maybe_unused]] const AccountBook::AccountBook &accountBook)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::getEntryIdWithRequestKey(
    [[maybe_unused]] const std::string &scope,
    [[maybe_unused]] const std::vector<uint8_t> &requestKey,
    [[maybe_unused]] uint64_t &entryId)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::getIdempotencyRecord(
    [[maybe_unused]] const std::string &scope,
    [[maybe_unused]] const std::vector<uint8_t> &requestKey,
    [[maybe_unused]] IdempotencyRecord &idempotencyRecord)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::storeIdempotencyRecord(
    [[maybe_unused]] const IdempotencyRecord &idempotencyRecord)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::deleteIdempotencyRecords(
    [[maybe_unused]] const std::chrono::milliseconds wallTime,
    [[maybe_unused]] uint64_t &deletedCount)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::storeUser([[maybe_unused]] const std::string &userName,
                                             [[maybe_unused]] const std::string &passwordHash)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::getPasswordHash([[maybe_unused]] const std::string &userName,
                                                   [[maybe_unused]] std::string &passwordHash)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::getAccountState(
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] AccountBook::AccountState &accountState)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::getStatementLines(
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] const uint64_t afterEntryId,
    [[maybe_unused]] const size_t maximumLineCount,
    [[maybe_unused]] std::vector<AccountBook::StatementLine> &statementLines,
    [[maybe_unused]] bool &more)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::getAuditRecords(
    [[maybe_unused]] const uint64_t firstSequence,
    [[maybe_unused]] const size_t maximumCount,
    [[maybe_unused]] std::vector<LedgerMessages::AuditRecord> &auditRecords)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::getAuditHead([[maybe_unused]] uint64_t &headSequence,
                                                [[maybe_unused]] std::vector<uint8_t> &headHash)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::getCurrencyTotals(
    [[maybe_unused]] std::map<std::string, int64_t> &currencyTotals)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::getOpenHoldCount([[maybe_unused]] uint64_t &openHoldCount)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::getRepeatedRequestCount(
    [[maybe_unused]] uint64_t &repeatedRequestCount)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::backup([[maybe_unused]] const std::string &targetPath)
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

DatabaseStatusType LedgerDatabase::probeWrite()
{
    // NETCOM_STUB
    return DatabaseStatusType::UNKNOWN;
}

std::string LedgerDatabase::getPath() const
{
    // NETCOM_STUB
    return {};
}

std::string LedgerDatabase::getShardName() const
{
    // NETCOM_STUB
    return {};
}

bool LedgerDatabase::getOpened() const
{
    // a database is open while it has a connection
    return this->database != nullptr;
}

} // namespace netcom::LedgerDatabase
