#include "../include/TokenAuthority.h"

namespace netcom::TokenAuthority {

std::string_view fromTokenStatusType([[maybe_unused]] const TokenStatusType tokenStatusType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

TokenStatusType toTokenStatusType([[maybe_unused]] const std::string_view tokenStatusType)
{
    // NETCOM_STUB
    return TokenStatusType::UNKNOWN;
}

std::vector<uint8_t> getTokenBytes([[maybe_unused]] const Token &token)
{
    // NETCOM_STUB
    return std::vector<uint8_t>();
}

bool readToken([[maybe_unused]] const uint8_t *data,
               [[maybe_unused]] const size_t size,
               [[maybe_unused]] Token &token)
{
    // NETCOM_STUB
    return false;
}

TokenAuthority::TokenAuthority(const Clock::Clock &clock,
                               const std::vector<uint8_t> &authenticationKey,
                               const std::chrono::milliseconds lifetime)
    : clock(clock)
    , authenticationKey(authenticationKey)
    , lifetime(lifetime)
{
    // NETCOM_STUB
}

TokenAuthority::~TokenAuthority()
{
    // NETCOM_STUB
}

TokenStatusType TokenAuthority::issue([[maybe_unused]] const std::string_view subject,
                                      [[maybe_unused]] const std::string_view audience,
                                      [[maybe_unused]] const std::vector<uint8_t> &binding,
                                      [[maybe_unused]] Token &token) const
{
    // NETCOM_STUB
    return TokenStatusType::UNKNOWN;
}

TokenStatusType TokenAuthority::verify([[maybe_unused]] const Token &token,
                                       [[maybe_unused]] const std::string_view audience,
                                       [[maybe_unused]] const std::vector<uint8_t> &binding) const
{
    // NETCOM_STUB
    return TokenStatusType::UNKNOWN;
}

std::chrono::milliseconds TokenAuthority::getLifetime() const
{
    // NETCOM_STUB
    return std::chrono::milliseconds::zero();
}

std::vector<uint8_t> TokenAuthority::getAuthenticatedBytes(
    [[maybe_unused]] const Token &token, [[maybe_unused]] const std::vector<uint8_t> &binding) const
{
    // NETCOM_STUB
    return std::vector<uint8_t>();
}

} // namespace netcom::TokenAuthority
