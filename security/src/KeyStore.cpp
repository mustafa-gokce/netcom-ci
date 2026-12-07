#include "../include/KeyStore.h"

namespace netcom::KeyStore {

KeyStore::KeyStore(const std::string &directory)
    : directory(directory)
{
    // NETCOM_STUB
}

KeyStore::~KeyStore()
{
    // NETCOM_STUB
}

CurveKeys::KeyStatusType KeyStore::saveKeyPair(
    [[maybe_unused]] const std::string &name,
    [[maybe_unused]] const CurveKeyPair::CurveKeyPair &curveKeyPair) const
{
    // NETCOM_STUB
    return CurveKeys::KeyStatusType::UNKNOWN;
}

CurveKeys::KeyStatusType KeyStore::loadPublicKey([[maybe_unused]] const std::string &name,
                                                 [[maybe_unused]] std::string &publicKey) const
{
    // NETCOM_STUB
    return CurveKeys::KeyStatusType::UNKNOWN;
}

CurveKeys::KeyStatusType KeyStore::loadKeyPair(
    [[maybe_unused]] const std::string &name,
    [[maybe_unused]] CurveKeyPair::CurveKeyPair &curveKeyPair) const
{
    // NETCOM_STUB
    return CurveKeys::KeyStatusType::UNKNOWN;
}

CurveKeys::KeyStatusType KeyStore::loadPublicKeys(
    [[maybe_unused]] const std::vector<std::string> &names,
    [[maybe_unused]] std::vector<std::string> &publicKeys) const
{
    // NETCOM_STUB
    return CurveKeys::KeyStatusType::UNKNOWN;
}

std::string KeyStore::getDirectory() const
{
    // NETCOM_STUB
    return std::string();
}

std::string KeyStore::getPublicKeyPath([[maybe_unused]] const std::string &name) const
{
    // NETCOM_STUB
    return std::string();
}

std::string KeyStore::getSecretKeyPath([[maybe_unused]] const std::string &name) const
{
    // NETCOM_STUB
    return std::string();
}

} // namespace netcom::KeyStore
