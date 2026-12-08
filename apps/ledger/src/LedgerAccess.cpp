#include "../include/LedgerAccess.h"

namespace netcom::LedgerAccess {

std::string getAccessListPath([[maybe_unused]] const std::string &keyDirectory)
{
    // NETCOM_STUB
    return {};
}

std::string getSessionKeyPath([[maybe_unused]] const std::string &keyDirectory)
{
    // NETCOM_STUB
    return {};
}

bool readAccessList([[maybe_unused]] const std::string &path,
                    [[maybe_unused]] std::vector<AccessEntry> &accessEntries)
{
    // NETCOM_STUB
    return false;
}

bool writeAccessList([[maybe_unused]] const std::string &path,
                     [[maybe_unused]] const std::vector<AccessEntry> &accessEntries)
{
    // NETCOM_STUB
    return false;
}

bool getAccessPolicy([[maybe_unused]] const KeyStore::KeyStore &keyStore,
                     [[maybe_unused]] const std::vector<AccessEntry> &accessEntries,
                     [[maybe_unused]] AccessPolicy::AccessPolicy &accessPolicy,
                     [[maybe_unused]] std::map<std::string, LedgerDefinitions::LedgerRoleType> &roles)
{
    // NETCOM_STUB
    return false;
}

bool readSessionKey([[maybe_unused]] const std::string &path,
                    [[maybe_unused]] std::vector<uint8_t> &sessionKey)
{
    // NETCOM_STUB
    return false;
}

bool writeSessionKey([[maybe_unused]] const std::string &path,
                     [[maybe_unused]] const std::vector<uint8_t> &sessionKey)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::LedgerAccess
