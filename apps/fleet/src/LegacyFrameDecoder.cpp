#include "../include/LegacyFrameDecoder.h"

namespace netcom::LegacyFrameDecoder {

std::vector<uint8_t> getLegacyFrameBytes([[maybe_unused]] const LegacyFrame &legacyFrame)
{
    // NETCOM_STUB
    return {};
}

std::vector<uint8_t> getLegacySamplePayload([[maybe_unused]] const LegacySample &legacySample)
{
    // NETCOM_STUB
    return {};
}

bool readLegacySample([[maybe_unused]] const std::vector<uint8_t> &payload,
                      [[maybe_unused]] LegacySample &legacySample)
{
    // NETCOM_STUB
    return false;
}

LegacyFrameDecoder::LegacyFrameDecoder(const size_t maximumBufferSize)
    : maximumBufferSize(maximumBufferSize)
    , buffer()
    , skippedByteCount(0)
    , crcErrorCount(0)
    , frameCount(0)
{
    // NETCOM_STUB
}

bool LegacyFrameDecoder::feed([[maybe_unused]] const uint8_t *data,
                              [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
    return false;
}

Definitions::MessageStatusType LegacyFrameDecoder::next([[maybe_unused]] LegacyFrame &legacyFrame)
{
    // NETCOM_STUB
    return Definitions::MessageStatusType::UNKNOWN;
}

uint64_t LegacyFrameDecoder::getSkippedByteCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t LegacyFrameDecoder::getCrcErrorCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t LegacyFrameDecoder::getFrameCount() const
{
    // NETCOM_STUB
    return 0;
}

size_t LegacyFrameDecoder::getBufferedSize() const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::LegacyFrameDecoder
