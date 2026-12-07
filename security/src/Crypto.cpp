#include "../include/Crypto.h"

namespace netcom::Crypto {

bool initialize()
{
    // NETCOM_STUB
    return false;
}

std::vector<uint8_t> getRandomBytes([[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
    return std::vector<uint8_t>();
}

bool hashPassword([[maybe_unused]] const std::string_view password,
                  [[maybe_unused]] std::string &passwordHash)
{
    // NETCOM_STUB
    return false;
}

bool getPasswordValid([[maybe_unused]] const std::string &passwordHash,
                      [[maybe_unused]] const std::string_view password)
{
    // NETCOM_STUB
    return false;
}

bool getEqual([[maybe_unused]] const std::vector<uint8_t> &first,
              [[maybe_unused]] const std::vector<uint8_t> &second)
{
    // NETCOM_STUB
    return false;
}

bool getHash([[maybe_unused]] const uint8_t *data,
             [[maybe_unused]] const size_t size,
             [[maybe_unused]] std::vector<uint8_t> &hash)
{
    // NETCOM_STUB
    return false;
}

bool getAuthenticator([[maybe_unused]] const uint8_t *data,
                      [[maybe_unused]] const size_t size,
                      [[maybe_unused]] const std::vector<uint8_t> &key,
                      [[maybe_unused]] std::vector<uint8_t> &authenticator)
{
    // NETCOM_STUB
    return false;
}

bool getAuthenticatorValid([[maybe_unused]] const uint8_t *data,
                           [[maybe_unused]] const size_t size,
                           [[maybe_unused]] const std::vector<uint8_t> &key,
                           [[maybe_unused]] const std::vector<uint8_t> &authenticator)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::Crypto
