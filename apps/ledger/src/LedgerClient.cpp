#include "../include/LedgerClient.h"

#include "../include/LedgerSettings.h"

namespace netcom::LedgerClient {

std::string getShardName([[maybe_unused]] const size_t shardIndex)
{
    // NETCOM_STUB
    return {};
}

std::vector<std::vector<std::string>> getDefaultShardEndpoints(
    [[maybe_unused]] const size_t shardCount)
{
    // NETCOM_STUB
    return {};
}

bool parseShardEndpoints([[maybe_unused]] const std::string_view text,
                         [[maybe_unused]] const size_t shardCount,
                         [[maybe_unused]] std::vector<std::vector<std::string>> &shardEndpoints,
                         [[maybe_unused]] std::string &reason)
{
    // NETCOM_STUB
    return false;
}

LedgerClient::LedgerClient(Context::Context &context,
                           const Clock::Clock &clock,
                           const LedgerClientOptions &ledgerClientOptions)
    : context(context)
    , clock(clock)
    , ledgerClientOptions(ledgerClientOptions)
    , shardMap(LedgerSettings::SHARD_MAP_SEED, LedgerSettings::SHARD_VIRTUAL_NODE_COUNT)
    , shardCollectors()
    , shardClients()
    , clearingCollector()
    , clearingClient()
    , token()
{
    // NETCOM_STUB
}

LedgerClient::~LedgerClient() {}

bool LedgerClient::open()
{
    // NETCOM_STUB
    [[maybe_unused]] const Context::Context &stubContext = this->context;
    [[maybe_unused]] const Clock::Clock &stubClock = this->clock;
    return false;
}

void LedgerClient::close()
{
    // NETCOM_STUB
}

LedgerDefinitions::LedgerStatusType LedgerClient::sendLoginRequest(
    [[maybe_unused]] const std::string &userName,
    [[maybe_unused]] const std::string &password,
    [[maybe_unused]] LedgerResult &ledgerResult)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType LedgerClient::sendOpenAccountRequest(
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] const Money::Money &openingAmount,
    [[maybe_unused]] const std::vector<uint8_t> &requestKey,
    [[maybe_unused]] LedgerResult &ledgerResult)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType LedgerClient::sendDepositRequest(
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] const Money::Money &amount,
    [[maybe_unused]] const std::vector<uint8_t> &requestKey,
    [[maybe_unused]] LedgerResult &ledgerResult)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType LedgerClient::sendWithdrawRequest(
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] const Money::Money &amount,
    [[maybe_unused]] const std::vector<uint8_t> &requestKey,
    [[maybe_unused]] LedgerResult &ledgerResult)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType LedgerClient::sendTransferRequest(
    [[maybe_unused]] const std::string &fromAccountName,
    [[maybe_unused]] const std::string &toAccountName,
    [[maybe_unused]] const Money::Money &amount,
    [[maybe_unused]] const std::vector<uint8_t> &requestKey,
    [[maybe_unused]] LedgerResult &ledgerResult)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType LedgerClient::sendBalanceRequest(
    [[maybe_unused]] const std::string &accountName, [[maybe_unused]] LedgerResult &ledgerResult)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType LedgerClient::sendStatementRequest(
    [[maybe_unused]] const std::string &accountName,
    [[maybe_unused]] const uint64_t afterEntryId,
    [[maybe_unused]] const uint32_t maximumLineCount,
    [[maybe_unused]] LedgerResult &ledgerResult)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

LedgerDefinitions::LedgerStatusType LedgerClient::sendBytes(
    [[maybe_unused]] const size_t shardIndex,
    [[maybe_unused]] const uint16_t messageType,
    [[maybe_unused]] const std::vector<uint8_t> &body,
    [[maybe_unused]] uint16_t &answerMessageType,
    [[maybe_unused]] std::vector<uint8_t> &answerBody,
    [[maybe_unused]] LedgerResult &ledgerResult)
{
    // NETCOM_STUB
    return LedgerDefinitions::LedgerStatusType::UNKNOWN;
}

const std::vector<uint8_t> &LedgerClient::getToken() const
{
    // NETCOM_STUB
    return this->token;
}

void LedgerClient::setToken([[maybe_unused]] const std::vector<uint8_t> &token)
{
    // NETCOM_STUB
}

size_t LedgerClient::getShardIndex([[maybe_unused]] const std::string &accountName) const
{
    // NETCOM_STUB
    return 0;
}

size_t LedgerClient::getShardCount() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::LedgerClient
