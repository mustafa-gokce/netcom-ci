#include "../include/LedgerMessages.h"

#include "../../../core/include/Definitions.h"
#include "../../../core/include/Settings.h"
#include "../../../message/include/MessageReader.h"
#include "../../../message/include/MessageWriter.h"
#include "../include/LedgerSettings.h"

namespace netcom::LedgerMessages {

LoginRequest::LoginRequest(const std::string &userName, const std::string &password)
    : GenericMessage()
    , userName(userName)
    , password(password)
{
    // NETCOM_STUB
}

LoginRequest::LoginRequest([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : GenericMessage()
    , userName()
    , password()
{
    // NETCOM_STUB
}

std::string LoginRequest::getUserName() const
{
    // expose the name of the user
    return this->userName;
}

std::string LoginRequest::getPassword() const
{
    // expose the password of the user
    return this->password;
}

LoginResponse::LoginResponse(const LedgerDefinitions::LedgerStatusType ledgerStatusType,
                             const std::vector<uint8_t> &token,
                             const std::chrono::milliseconds expiryTime)
    : GenericMessage()
    , ledgerStatusType(ledgerStatusType)
    , token(token)
    , expiryTime(expiryTime)
{
    // NETCOM_STUB
}

LoginResponse::LoginResponse([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : GenericMessage()
    , ledgerStatusType(LedgerDefinitions::LedgerStatusType::UNKNOWN)
    , token()
    , expiryTime(std::chrono::milliseconds::zero())
{
    // NETCOM_STUB
}

LedgerDefinitions::LedgerStatusType LoginResponse::getLedgerStatusType() const
{
    // expose the ledger status of the answer
    return this->ledgerStatusType;
}

const std::vector<uint8_t> &LoginResponse::getToken() const
{
    // expose the session token
    return this->token;
}

std::chrono::milliseconds LoginResponse::getExpiryTime() const
{
    // expose the wall time at which the token expires
    return this->expiryTime;
}

OpenAccountRequest::OpenAccountRequest(const std::vector<uint8_t> &requestKey,
                                       const std::string &accountName,
                                       const Money::Money &openingAmount,
                                       const std::vector<uint8_t> &token)
    : GenericMessage()
    , requestKey(requestKey)
    , accountName(accountName)
    , openingAmount(openingAmount)
    , token(token)
{
    // NETCOM_STUB
}

OpenAccountRequest::OpenAccountRequest([[maybe_unused]] const uint8_t *data,
                                       [[maybe_unused]] const size_t size)
    : GenericMessage()
    , requestKey()
    , accountName()
    , openingAmount()
    , token()
{
    // NETCOM_STUB
}

const std::vector<uint8_t> &OpenAccountRequest::getRequestKey() const
{
    // expose the idempotency key of the request
    return this->requestKey;
}

std::string OpenAccountRequest::getAccountName() const
{
    // expose the name of the account
    return this->accountName;
}

const Money::Money &OpenAccountRequest::getOpeningAmount() const
{
    // expose the opening amount and currency of the account
    return this->openingAmount;
}

const std::vector<uint8_t> &OpenAccountRequest::getToken() const
{
    // expose the session token
    return this->token;
}

std::vector<uint8_t> OpenAccountRequest::getContentBytes() const
{
    // NETCOM_STUB
    return {};
}

DepositRequest::DepositRequest(const std::vector<uint8_t> &requestKey,
                               const std::string &accountName,
                               const Money::Money &amount,
                               const std::vector<uint8_t> &token)
    : GenericMessage()
    , requestKey(requestKey)
    , accountName(accountName)
    , amount(amount)
    , token(token)
{
    // NETCOM_STUB
}

DepositRequest::DepositRequest([[maybe_unused]] const uint8_t *data,
                               [[maybe_unused]] const size_t size)
    : GenericMessage()
    , requestKey()
    , accountName()
    , amount()
    , token()
{
    // NETCOM_STUB
}

const std::vector<uint8_t> &DepositRequest::getRequestKey() const
{
    // expose the idempotency key of the request
    return this->requestKey;
}

std::string DepositRequest::getAccountName() const
{
    // expose the name of the account
    return this->accountName;
}

const Money::Money &DepositRequest::getAmount() const
{
    // expose the amount of the deposit
    return this->amount;
}

const std::vector<uint8_t> &DepositRequest::getToken() const
{
    // expose the session token
    return this->token;
}

std::vector<uint8_t> DepositRequest::getContentBytes() const
{
    // NETCOM_STUB
    return {};
}

WithdrawRequest::WithdrawRequest(const std::vector<uint8_t> &requestKey,
                                 const std::string &accountName,
                                 const Money::Money &amount,
                                 const std::vector<uint8_t> &token)
    : GenericMessage()
    , requestKey(requestKey)
    , accountName(accountName)
    , amount(amount)
    , token(token)
{
    // NETCOM_STUB
}

WithdrawRequest::WithdrawRequest([[maybe_unused]] const uint8_t *data,
                                 [[maybe_unused]] const size_t size)
    : GenericMessage()
    , requestKey()
    , accountName()
    , amount()
    , token()
{
    // NETCOM_STUB
}

const std::vector<uint8_t> &WithdrawRequest::getRequestKey() const
{
    // expose the idempotency key of the request
    return this->requestKey;
}

std::string WithdrawRequest::getAccountName() const
{
    // expose the name of the account
    return this->accountName;
}

const Money::Money &WithdrawRequest::getAmount() const
{
    // expose the amount of the withdrawal
    return this->amount;
}

const std::vector<uint8_t> &WithdrawRequest::getToken() const
{
    // expose the session token
    return this->token;
}

std::vector<uint8_t> WithdrawRequest::getContentBytes() const
{
    // NETCOM_STUB
    return {};
}

TransferRequest::TransferRequest(const std::vector<uint8_t> &requestKey,
                                 const std::string &fromAccountName,
                                 const std::string &toAccountName,
                                 const Money::Money &amount,
                                 const std::vector<uint8_t> &token)
    : GenericMessage()
    , requestKey(requestKey)
    , fromAccountName(fromAccountName)
    , toAccountName(toAccountName)
    , amount(amount)
    , token(token)
{
    // NETCOM_STUB
}

TransferRequest::TransferRequest([[maybe_unused]] const uint8_t *data,
                                 [[maybe_unused]] const size_t size)
    : GenericMessage()
    , requestKey()
    , fromAccountName()
    , toAccountName()
    , amount()
    , token()
{
    // NETCOM_STUB
}

const std::vector<uint8_t> &TransferRequest::getRequestKey() const
{
    // expose the idempotency key of the request
    return this->requestKey;
}

std::string TransferRequest::getFromAccountName() const
{
    // expose the name of the source account
    return this->fromAccountName;
}

std::string TransferRequest::getToAccountName() const
{
    // expose the name of the target account
    return this->toAccountName;
}

const Money::Money &TransferRequest::getAmount() const
{
    // expose the amount of the transfer
    return this->amount;
}

const std::vector<uint8_t> &TransferRequest::getToken() const
{
    // expose the session token
    return this->token;
}

std::vector<uint8_t> TransferRequest::getContentBytes() const
{
    // NETCOM_STUB
    return {};
}

EntryResponse::EntryResponse(const LedgerDefinitions::LedgerStatusType ledgerStatusType,
                             const uint64_t entryId,
                             const Money::Money &balance)
    : GenericMessage()
    , ledgerStatusType(ledgerStatusType)
    , entryId(entryId)
    , balance(balance)
{
    // NETCOM_STUB
}

EntryResponse::EntryResponse([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : GenericMessage()
    , ledgerStatusType(LedgerDefinitions::LedgerStatusType::UNKNOWN)
    , entryId(0)
    , balance()
{
    // NETCOM_STUB
}

LedgerDefinitions::LedgerStatusType EntryResponse::getLedgerStatusType() const
{
    // expose the ledger status of the answer
    return this->ledgerStatusType;
}

uint64_t EntryResponse::getEntryId() const
{
    // expose the id of the posted entry
    return this->entryId;
}

const Money::Money &EntryResponse::getBalance() const
{
    // expose the balance of the account after the entry
    return this->balance;
}

BalanceRequest::BalanceRequest(const std::string &accountName, const std::vector<uint8_t> &token)
    : GenericMessage()
    , accountName(accountName)
    , token(token)
{
    // NETCOM_STUB
}

BalanceRequest::BalanceRequest([[maybe_unused]] const uint8_t *data,
                               [[maybe_unused]] const size_t size)
    : GenericMessage()
    , accountName()
    , token()
{
    // NETCOM_STUB
}

std::string BalanceRequest::getAccountName() const
{
    // expose the name of the account
    return this->accountName;
}

const std::vector<uint8_t> &BalanceRequest::getToken() const
{
    // expose the session token
    return this->token;
}

BalanceResponse::BalanceResponse(const LedgerDefinitions::LedgerStatusType ledgerStatusType,
                                 const Money::Money &balance,
                                 const Money::Money &heldAmount)
    : GenericMessage()
    , ledgerStatusType(ledgerStatusType)
    , balance(balance)
    , heldAmount(heldAmount)
{
    // NETCOM_STUB
}

BalanceResponse::BalanceResponse([[maybe_unused]] const uint8_t *data,
                                 [[maybe_unused]] const size_t size)
    : GenericMessage()
    , ledgerStatusType(LedgerDefinitions::LedgerStatusType::UNKNOWN)
    , balance()
    , heldAmount()
{
    // NETCOM_STUB
}

LedgerDefinitions::LedgerStatusType BalanceResponse::getLedgerStatusType() const
{
    // expose the ledger status of the answer
    return this->ledgerStatusType;
}

const Money::Money &BalanceResponse::getBalance() const
{
    // expose the balance of the account
    return this->balance;
}

const Money::Money &BalanceResponse::getHeldAmount() const
{
    // expose the part of the balance that open holds keep
    return this->heldAmount;
}

StatementRequest::StatementRequest(const std::string &accountName,
                                   const uint64_t afterEntryId,
                                   const uint32_t maximumLineCount,
                                   const std::vector<uint8_t> &token)
    : GenericMessage()
    , accountName(accountName)
    , afterEntryId(afterEntryId)
    , maximumLineCount(maximumLineCount)
    , token(token)
{
    // NETCOM_STUB
}

StatementRequest::StatementRequest([[maybe_unused]] const uint8_t *data,
                                   [[maybe_unused]] const size_t size)
    : GenericMessage()
    , accountName()
    , afterEntryId(0)
    , maximumLineCount(0)
    , token()
{
    // NETCOM_STUB
}

std::string StatementRequest::getAccountName() const
{
    // expose the name of the account
    return this->accountName;
}

uint64_t StatementRequest::getAfterEntryId() const
{
    // expose the entry id after which the page starts
    return this->afterEntryId;
}

uint32_t StatementRequest::getMaximumLineCount() const
{
    // expose the largest number of lines of the page
    return this->maximumLineCount;
}

const std::vector<uint8_t> &StatementRequest::getToken() const
{
    // expose the session token
    return this->token;
}

StatementResponse::StatementResponse(const LedgerDefinitions::LedgerStatusType ledgerStatusType,
                                     const std::vector<AccountBook::StatementLine> &statementLines,
                                     const bool more)
    : GenericMessage()
    , ledgerStatusType(ledgerStatusType)
    , statementLines(statementLines)
    , more(more)
{
    // NETCOM_STUB
}

StatementResponse::StatementResponse([[maybe_unused]] const uint8_t *data,
                                     [[maybe_unused]] const size_t size)
    : GenericMessage()
    , ledgerStatusType(LedgerDefinitions::LedgerStatusType::UNKNOWN)
    , statementLines()
    , more(false)
{
    // NETCOM_STUB
}

LedgerDefinitions::LedgerStatusType StatementResponse::getLedgerStatusType() const
{
    // expose the ledger status of the answer
    return this->ledgerStatusType;
}

const std::vector<AccountBook::StatementLine> &StatementResponse::getStatementLines() const
{
    // expose the lines of the page in entry id order
    return this->statementLines;
}

bool StatementResponse::getMore() const
{
    // expose the lines after this page exist
    return this->more;
}

HoldRequest::HoldRequest(const std::vector<uint8_t> &requestKey,
                         const std::vector<uint8_t> &holdKey,
                         const std::string &accountName,
                         const Money::Money &amount,
                         const std::string &ownerName)
    : GenericMessage()
    , requestKey(requestKey)
    , holdKey(holdKey)
    , accountName(accountName)
    , amount(amount)
    , ownerName(ownerName)
{
    // NETCOM_STUB
}

HoldRequest::HoldRequest([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : GenericMessage()
    , requestKey()
    , holdKey()
    , accountName()
    , amount()
    , ownerName()
{
    // NETCOM_STUB
}

const std::vector<uint8_t> &HoldRequest::getRequestKey() const
{
    // expose the idempotency key of the request
    return this->requestKey;
}

const std::vector<uint8_t> &HoldRequest::getHoldKey() const
{
    // expose the key of the hold
    return this->holdKey;
}

std::string HoldRequest::getAccountName() const
{
    // expose the name of the account
    return this->accountName;
}

const Money::Money &HoldRequest::getAmount() const
{
    // expose the amount to hold
    return this->amount;
}

std::string HoldRequest::getOwnerName() const
{
    // expose the user on whose behalf the money is held
    return this->ownerName;
}

CreditRequest::CreditRequest(const std::vector<uint8_t> &requestKey,
                             const std::vector<uint8_t> &holdKey,
                             const std::string &accountName,
                             const Money::Money &amount)
    : GenericMessage()
    , requestKey(requestKey)
    , holdKey(holdKey)
    , accountName(accountName)
    , amount(amount)
{
    // NETCOM_STUB
}

CreditRequest::CreditRequest([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : GenericMessage()
    , requestKey()
    , holdKey()
    , accountName()
    , amount()
{
    // NETCOM_STUB
}

const std::vector<uint8_t> &CreditRequest::getRequestKey() const
{
    // expose the idempotency key of the request
    return this->requestKey;
}

const std::vector<uint8_t> &CreditRequest::getHoldKey() const
{
    // expose the key of the hold
    return this->holdKey;
}

std::string CreditRequest::getAccountName() const
{
    // expose the name of the account
    return this->accountName;
}

const Money::Money &CreditRequest::getAmount() const
{
    // expose the amount to credit
    return this->amount;
}

SettleRequest::SettleRequest(const std::vector<uint8_t> &requestKey,
                             const std::vector<uint8_t> &holdKey)
    : GenericMessage()
    , requestKey(requestKey)
    , holdKey(holdKey)
{
    // NETCOM_STUB
}

SettleRequest::SettleRequest([[maybe_unused]] const uint8_t *data,
                             [[maybe_unused]] const size_t size)
    : GenericMessage()
    , requestKey()
    , holdKey()
{
    // NETCOM_STUB
}

const std::vector<uint8_t> &SettleRequest::getRequestKey() const
{
    // expose the idempotency key of the request
    return this->requestKey;
}

const std::vector<uint8_t> &SettleRequest::getHoldKey() const
{
    // expose the key of the hold
    return this->holdKey;
}

ReverseRequest::ReverseRequest(const std::vector<uint8_t> &requestKey,
                               const std::vector<uint8_t> &holdKey)
    : GenericMessage()
    , requestKey(requestKey)
    , holdKey(holdKey)
{
    // NETCOM_STUB
}

ReverseRequest::ReverseRequest([[maybe_unused]] const uint8_t *data,
                               [[maybe_unused]] const size_t size)
    : GenericMessage()
    , requestKey()
    , holdKey()
{
    // NETCOM_STUB
}

const std::vector<uint8_t> &ReverseRequest::getRequestKey() const
{
    // expose the idempotency key of the request
    return this->requestKey;
}

const std::vector<uint8_t> &ReverseRequest::getHoldKey() const
{
    // expose the key of the hold
    return this->holdKey;
}

AuditEntry::AuditEntry(const std::string &shardName,
                       const uint64_t sequence,
                       const uint64_t entryId,
                       const AccountBook::BookEntry &bookEntry,
                       const std::chrono::milliseconds wallTime,
                       const std::string &scope,
                       const std::vector<uint8_t> &requestKey,
                       const std::string &ownerName)
    : GenericMessage()
    , shardName(shardName)
    , sequence(sequence)
    , entryId(entryId)
    , bookEntry(bookEntry)
    , wallTime(wallTime)
    , scope(scope)
    , requestKey(requestKey)
    , ownerName(ownerName)
{
    // NETCOM_STUB
}

AuditEntry::AuditEntry([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : GenericMessage()
    , shardName()
    , sequence(0)
    , entryId(0)
    , bookEntry()
    , wallTime(std::chrono::milliseconds::zero())
    , scope()
    , requestKey()
    , ownerName()
{
    // NETCOM_STUB
}

std::string AuditEntry::getShardName() const
{
    // expose the name of the shard
    return this->shardName;
}

uint64_t AuditEntry::getSequence() const
{
    // expose the sequence of the record in the chain of its shard
    return this->sequence;
}

uint64_t AuditEntry::getEntryId() const
{
    // expose the id of the entry on its shard
    return this->entryId;
}

const AccountBook::BookEntry &AuditEntry::getBookEntry() const
{
    // expose the entry with its postings
    return this->bookEntry;
}

std::chrono::milliseconds AuditEntry::getWallTime() const
{
    // expose the wall time of the entry
    return this->wallTime;
}

std::string AuditEntry::getScope() const
{
    // expose the idempotency scope of the request
    return this->scope;
}

const std::vector<uint8_t> &AuditEntry::getRequestKey() const
{
    // expose the idempotency key of the request
    return this->requestKey;
}

std::string AuditEntry::getOwnerName() const
{
    // expose the owner of an opened account
    return this->ownerName;
}

AuditRecord::AuditRecord(const std::vector<uint8_t> &entryBytes,
                         const std::vector<uint8_t> &recordHash)
    : GenericMessage()
    , entryBytes(entryBytes)
    , recordHash(recordHash)
{
    // NETCOM_STUB
}

AuditRecord::AuditRecord([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : GenericMessage()
    , entryBytes()
    , recordHash()
{
    // NETCOM_STUB
}

const std::vector<uint8_t> &AuditRecord::getEntryBytes() const
{
    // expose the MessagePack bytes of the audit entry
    return this->entryBytes;
}

const std::vector<uint8_t> &AuditRecord::getRecordHash() const
{
    // expose the hash that chains the record to the one before
    return this->recordHash;
}

AuditHead::AuditHead(const std::string &shardName,
                     const uint64_t headSequence,
                     const std::vector<uint8_t> &headHash)
    : GenericMessage()
    , shardName(shardName)
    , headSequence(headSequence)
    , headHash(headHash)
{
    // NETCOM_STUB
}

AuditHead::AuditHead([[maybe_unused]] const uint8_t *data, [[maybe_unused]] const size_t size)
    : GenericMessage()
    , shardName()
    , headSequence(0)
    , headHash()
{
    // NETCOM_STUB
}

std::string AuditHead::getShardName() const
{
    // expose the name of the shard
    return this->shardName;
}

uint64_t AuditHead::getHeadSequence() const
{
    // expose the sequence of the newest record
    return this->headSequence;
}

const std::vector<uint8_t> &AuditHead::getHeadHash() const
{
    // expose the hash of the newest record
    return this->headHash;
}

AuditRangeRequest::AuditRangeRequest(const uint64_t firstSequence, const uint64_t lastSequence)
    : GenericMessage()
    , firstSequence(firstSequence)
    , lastSequence(lastSequence)
{
    // NETCOM_STUB
}

AuditRangeRequest::AuditRangeRequest([[maybe_unused]] const uint8_t *data,
                                     [[maybe_unused]] const size_t size)
    : GenericMessage()
    , firstSequence(0)
    , lastSequence(0)
{
    // NETCOM_STUB
}

uint64_t AuditRangeRequest::getFirstSequence() const
{
    // expose the first sequence of the range
    return this->firstSequence;
}

uint64_t AuditRangeRequest::getLastSequence() const
{
    // expose the last sequence of the range
    return this->lastSequence;
}

AuditRangeResponse::AuditRangeResponse(const LedgerDefinitions::LedgerStatusType ledgerStatusType,
                                       const std::vector<AuditRecord> &auditRecords,
                                       const uint64_t headSequence)
    : GenericMessage()
    , ledgerStatusType(ledgerStatusType)
    , auditRecords(auditRecords)
    , headSequence(headSequence)
{
    // NETCOM_STUB
}

AuditRangeResponse::AuditRangeResponse([[maybe_unused]] const uint8_t *data,
                                       [[maybe_unused]] const size_t size)
    : GenericMessage()
    , ledgerStatusType(LedgerDefinitions::LedgerStatusType::UNKNOWN)
    , auditRecords()
    , headSequence(0)
{
    // NETCOM_STUB
}

LedgerDefinitions::LedgerStatusType AuditRangeResponse::getLedgerStatusType() const
{
    // expose the ledger status of the answer
    return this->ledgerStatusType;
}

const std::vector<AuditRecord> &AuditRangeResponse::getAuditRecords() const
{
    // expose the sealed records in sequence order
    return this->auditRecords;
}

uint64_t AuditRangeResponse::getHeadSequence() const
{
    // expose the sequence of the newest record of the shard
    return this->headSequence;
}

} // namespace netcom::LedgerMessages
