#include "../include/FirmwareDownloader.h"

namespace netcom::FirmwareDownloader {

FirmwareDownloader::FirmwareDownloader(const std::string_view deviceName,
                                       const std::string_view firmwareVersion,
                                       const size_t creditWindow)
    : deviceName(deviceName)
    , creditWindow(creditWindow)
    , firmwareVersion(firmwareVersion)
    , rolloutStateType(FleetDefinitions::RolloutStateType::IDLE)
    , rolloutId(0)
    , imageVersion()
    , imageSize(0)
    , chunkSize(0)
    , chunkCount(0)
    , imageHash()
    , image()
    , receivedChunks()
    , inFlightChunks()
    , nextChunkIndex(0)
    , confirmedChunkCount(0)
    , resumeCount(0)
    , detail()
{
    // NETCOM_STUB
}

bool FirmwareDownloader::onReceivedManifest([[maybe_unused]] const FleetMessages::Manifest &manifest)
{
    // NETCOM_STUB
    return false;
}

std::vector<uint32_t> FirmwareDownloader::getChunkRequests()
{
    // NETCOM_STUB
    return {};
}

void FirmwareDownloader::onReceivedChunk([[maybe_unused]] const FleetMessages::Chunk &chunk)
{
    // NETCOM_STUB
}

void FirmwareDownloader::onDropout()
{
    // NETCOM_STUB
}

void FirmwareDownloader::onRetryExhausted([[maybe_unused]] const std::string_view detail)
{
    // NETCOM_STUB
}

FleetMessages::RolloutStatus FirmwareDownloader::getRolloutStatus() const
{
    // NETCOM_STUB
    return FleetMessages::RolloutStatus(this->rolloutId,
                                        this->deviceName,
                                        this->rolloutStateType,
                                        this->firmwareVersion,
                                        this->confirmedChunkCount,
                                        this->resumeCount,
                                        this->detail);
}

FleetDefinitions::RolloutStateType FirmwareDownloader::getRolloutStateType() const
{
    // NETCOM_STUB
    return FleetDefinitions::RolloutStateType::UNKNOWN;
}

std::string FirmwareDownloader::getFirmwareVersion() const
{
    // NETCOM_STUB
    return {};
}

uint64_t FirmwareDownloader::getRolloutId() const
{
    // NETCOM_STUB
    return 0;
}

uint32_t FirmwareDownloader::getConfirmedChunkCount() const
{
    // NETCOM_STUB
    return 0;
}

size_t FirmwareDownloader::getInFlightCount() const
{
    // NETCOM_STUB
    return 0;
}

uint32_t FirmwareDownloader::getResumeCount() const
{
    // NETCOM_STUB
    return 0;
}

std::string FirmwareDownloader::getDetail() const
{
    // NETCOM_STUB
    return {};
}

void FirmwareDownloader::verifyImage()
{
    // NETCOM_STUB
}

} // namespace netcom::FirmwareDownloader
