#include "../include/AuditChain.h"

namespace netcom::AuditChain {

std::string_view fromChainStatusType([[maybe_unused]] const ChainStatusType chainStatusType)
{
    // NETCOM_STUB
    return {};
}

ChainStatusType toChainStatusType([[maybe_unused]] const std::string_view chainStatusType)
{
    // NETCOM_STUB
    return ChainStatusType::UNKNOWN;
}

std::vector<uint8_t> getGenesisHash()
{
    // NETCOM_STUB
    return {};
}

bool getNextHash([[maybe_unused]] const std::vector<uint8_t> &previousHash,
                 [[maybe_unused]] const std::vector<uint8_t> &entryBytes,
                 [[maybe_unused]] std::vector<uint8_t> &recordHash)
{
    // NETCOM_STUB
    return false;
}

AuditChain::AuditChain(const std::string &shardName)
    : shardName(shardName)
    , headSequence(0)
    , headHash()
{
    // NETCOM_STUB
}

AuditChain::~AuditChain() {}

ChainStatusType AuditChain::verify([[maybe_unused]] const LedgerMessages::AuditRecord &auditRecord)
{
    // NETCOM_STUB
    return ChainStatusType::UNKNOWN;
}

bool AuditChain::seal([[maybe_unused]] const LedgerMessages::AuditEntry &auditEntry,
                      [[maybe_unused]] LedgerMessages::AuditRecord &auditRecord)
{
    // NETCOM_STUB
    return false;
}

void AuditChain::reset([[maybe_unused]] const uint64_t headSequence,
                       [[maybe_unused]] const std::vector<uint8_t> &headHash)
{
    // NETCOM_STUB
}

std::string AuditChain::getShardName() const
{
    // NETCOM_STUB
    return {};
}

uint64_t AuditChain::getHeadSequence() const
{
    // expose the sequence of the head
    return this->headSequence;
}

const std::vector<uint8_t> &AuditChain::getHeadHash() const
{
    // NETCOM_STUB
    return this->headHash;
}

} // namespace netcom::AuditChain
