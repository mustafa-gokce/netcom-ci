#include "../include/CurveKeys.h"

namespace netcom::CurveKeys {

std::string_view fromKeyStatusType([[maybe_unused]] const KeyStatusType keyStatusType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

KeyStatusType toKeyStatusType([[maybe_unused]] const std::string_view keyStatusType)
{
    // NETCOM_STUB
    return KeyStatusType::UNKNOWN;
}

KeyStatusType generate([[maybe_unused]] CurveKeyPair::CurveKeyPair &curveKeyPair)
{
    // NETCOM_STUB
    return KeyStatusType::UNKNOWN;
}

KeyStatusType getPublicKey([[maybe_unused]] const std::string &secretKey,
                           [[maybe_unused]] std::string &publicKey)
{
    // NETCOM_STUB
    return KeyStatusType::UNKNOWN;
}

KeyStatusType getZ85Text([[maybe_unused]] const std::vector<uint8_t> &data,
                         [[maybe_unused]] std::string &text)
{
    // NETCOM_STUB
    return KeyStatusType::UNKNOWN;
}

KeyStatusType getZ85Bytes([[maybe_unused]] const std::string_view text,
                          [[maybe_unused]] std::vector<uint8_t> &data)
{
    // NETCOM_STUB
    return KeyStatusType::UNKNOWN;
}

KeyStatusType getKeyStatusType([[maybe_unused]] const std::string_view keyText)
{
    // NETCOM_STUB
    return KeyStatusType::UNKNOWN;
}

} // namespace netcom::CurveKeys
