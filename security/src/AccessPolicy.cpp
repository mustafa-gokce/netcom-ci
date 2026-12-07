#include "../include/AccessPolicy.h"

namespace netcom::AccessPolicy {

uint16_t fromZapStatusType([[maybe_unused]] const ZapStatusType zapStatusType)
{
    // NETCOM_STUB
    return 0;
}

ZapStatusType toZapStatusType([[maybe_unused]] const uint16_t zapStatusType)
{
    // NETCOM_STUB
    return ZapStatusType::UNKNOWN;
}

std::string_view getZapStatusTypeText([[maybe_unused]] const ZapStatusType zapStatusType)
{
    // NETCOM_STUB
    return {"UNKNOWN"};
}

AccessPolicy::AccessPolicy()
    : domainPolicies()
{
    // NETCOM_STUB
}

void AccessPolicy::addDomain([[maybe_unused]] const std::string &domain)
{
    // NETCOM_STUB
}

void AccessPolicy::allowCurveKey([[maybe_unused]] const std::string &domain,
                                 [[maybe_unused]] const std::string &keyName,
                                 [[maybe_unused]] const std::string &publicKey)
{
    // NETCOM_STUB
}

void AccessPolicy::removeCurveKey([[maybe_unused]] const std::string &domain,
                                  [[maybe_unused]] const std::string &publicKey)
{
    // NETCOM_STUB
}

void AccessPolicy::allowPlainUser([[maybe_unused]] const std::string &domain,
                                  [[maybe_unused]] const std::string &userName,
                                  [[maybe_unused]] const std::string &passwordHash)
{
    // NETCOM_STUB
}

void AccessPolicy::allowNull([[maybe_unused]] const std::string &domain)
{
    // NETCOM_STUB
}

void AccessPolicy::allowAddress([[maybe_unused]] const std::string &domain,
                                [[maybe_unused]] const std::string &address)
{
    // NETCOM_STUB
}

void AccessPolicy::denyAddress([[maybe_unused]] const std::string &domain,
                               [[maybe_unused]] const std::string &address)
{
    // NETCOM_STUB
}

ZapStatusType AccessPolicy::decide([[maybe_unused]] const ZapRequest &zapRequest,
                                   [[maybe_unused]] std::string &userId) const
{
    // NETCOM_STUB
    return ZapStatusType::UNKNOWN;
}

bool AccessPolicy::getDomainKnown([[maybe_unused]] const std::string &domain) const
{
    // NETCOM_STUB
    return false;
}

size_t AccessPolicy::getCurveKeyCount([[maybe_unused]] const std::string &domain) const
{
    // NETCOM_STUB
    return 0;
}

} // namespace netcom::AccessPolicy
