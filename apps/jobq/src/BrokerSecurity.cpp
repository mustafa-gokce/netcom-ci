#include "../include/BrokerSecurity.h"

namespace netcom::BrokerSecurity {

std::string_view fromRoleType([[maybe_unused]] const RoleType roleType)
{
    // NETCOM_STUB
    return {};
}

RoleType toRoleType([[maybe_unused]] const std::string_view roleType)
{
    // NETCOM_STUB
    return RoleType::UNKNOWN;
}

BrokerSecurity::BrokerSecurity(const size_t clientBurstCount,
                               const std::chrono::milliseconds clientRefillPeriod,
                               const size_t maximumClientUnfinishedCount)
    : clientBurstCount(clientBurstCount)
    , clientRefillPeriod(clientRefillPeriod)
    , maximumClientUnfinishedCount(maximumClientUnfinishedCount)
    , policyLoaded(false)
    , keyPermissions()
    , rateLimiters()
    , submissionTimes()
    , refusedCount(0)
{
    // NETCOM_STUB
}

bool BrokerSecurity::loadPolicy([[maybe_unused]] const std::string &keyDirectory,
                                [[maybe_unused]] std::string &errorText)
{
    // NETCOM_STUB
    return false;
}

JobqDefinitions::JobqStatusType BrokerSecurity::checkWorker(
    [[maybe_unused]] const std::string &userId,
    [[maybe_unused]] const std::string_view service) const
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

JobqDefinitions::JobqStatusType BrokerSecurity::checkSubmission(
    [[maybe_unused]] const std::string &clientName,
    [[maybe_unused]] const std::string &userId,
    [[maybe_unused]] const std::string_view service,
    [[maybe_unused]] const size_t payloadSize,
    [[maybe_unused]] const size_t clientUnfinishedCount,
    [[maybe_unused]] const std::chrono::milliseconds currentTime,
    [[maybe_unused]] uint64_t &limit)
{
    // NETCOM_STUB
    return JobqDefinitions::JobqStatusType::UNKNOWN;
}

bool BrokerSecurity::checkOperator([[maybe_unused]] const std::string &userId) const
{
    // NETCOM_STUB
    return false;
}

size_t BrokerSecurity::removeIdleClients([[maybe_unused]] const std::chrono::milliseconds currentTime)
{
    // NETCOM_STUB
    return 0;
}

AccessPolicy::AccessPolicy BrokerSecurity::getAccessPolicy() const
{
    // NETCOM_STUB
    return AccessPolicy::AccessPolicy();
}

bool BrokerSecurity::getPolicyLoaded() const
{
    // NETCOM_STUB
    return false;
}

bool BrokerSecurity::getKeyPermission([[maybe_unused]] const std::string &keyName,
                                      [[maybe_unused]] KeyPermission &keyPermission) const
{
    // NETCOM_STUB
    return false;
}

size_t BrokerSecurity::getClientCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t BrokerSecurity::getRefusedCount() const
{
    // NETCOM_STUB
    return 0;
}

bool BrokerSecurity::parsePolicyLine([[maybe_unused]] const std::string &line,
                                     [[maybe_unused]] KeyPermission &keyPermission,
                                     [[maybe_unused]] std::string &errorText)
{
    // NETCOM_STUB
    return false;
}

} // namespace netcom::BrokerSecurity
