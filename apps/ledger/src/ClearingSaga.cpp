#include "../include/ClearingSaga.h"

namespace netcom::ClearingSaga {

std::string_view fromSagaStateType([[maybe_unused]] const SagaStateType sagaStateType)
{
    // NETCOM_STUB
    return {};
}

SagaStateType toSagaStateType([[maybe_unused]] const std::string_view sagaStateType)
{
    // NETCOM_STUB
    return SagaStateType::UNKNOWN;
}

std::string_view fromSagaStepType([[maybe_unused]] const SagaStepType sagaStepType)
{
    // NETCOM_STUB
    return {};
}

SagaStepType toSagaStepType([[maybe_unused]] const std::string_view sagaStepType)
{
    // NETCOM_STUB
    return SagaStepType::UNKNOWN;
}

std::vector<uint8_t> getSagaRecordBytes([[maybe_unused]] const SagaRecord &sagaRecord)
{
    // NETCOM_STUB
    return {};
}

bool readSagaRecord([[maybe_unused]] const uint8_t *data,
                    [[maybe_unused]] const size_t size,
                    [[maybe_unused]] SagaRecord &sagaRecord)
{
    // NETCOM_STUB
    return false;
}

std::vector<uint8_t> getStepRequestKey([[maybe_unused]] const std::vector<uint8_t> &holdKey,
                                       [[maybe_unused]] const SagaStepType sagaStepType)
{
    // NETCOM_STUB
    return {};
}

ClearingSaga::ClearingSaga(const SagaRecord &sagaRecord)
    : sagaRecord(sagaRecord)
    , attemptCount(0)
{
    // NETCOM_STUB
}

ClearingSaga::~ClearingSaga() {}

SagaStepType ClearingSaga::getNextStepType() const
{
    // NETCOM_STUB
    return SagaStepType::UNKNOWN;
}

bool ClearingSaga::onReceivedStepResult(
    [[maybe_unused]] const SagaStepType sagaStepType,
    [[maybe_unused]] const LedgerDefinitions::LedgerStatusType ledgerStatusType,
    [[maybe_unused]] const uint64_t entryId,
    [[maybe_unused]] const Money::Money &balance,
    [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return false;
}

uint32_t ClearingSaga::onSentStep()
{
    // NETCOM_STUB
    return 0;
}

const SagaRecord &ClearingSaga::getSagaRecord() const
{
    // NETCOM_STUB
    return this->sagaRecord;
}

bool ClearingSaga::getEnded() const
{
    // NETCOM_STUB
    return false;
}

uint32_t ClearingSaga::getAttemptCount() const
{
    // expose the attempts of the next step
    return this->attemptCount;
}

} // namespace netcom::ClearingSaga
