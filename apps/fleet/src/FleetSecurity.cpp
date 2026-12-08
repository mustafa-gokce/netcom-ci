#include "../include/FleetSecurity.h"

namespace netcom::FleetSecurity {

std::string_view getZapDomain(
    [[maybe_unused]] const FleetDefinitions::ConsumerClassType consumerClassType)
{
    // NETCOM_STUB
    return {};
}

std::string getAllowListLine([[maybe_unused]] const AllowListEntry &allowListEntry)
{
    // NETCOM_STUB
    return {};
}

std::string getEnrolmentRecordText([[maybe_unused]] const std::string &deviceName,
                                   [[maybe_unused]] const std::string &publicKey,
                                   [[maybe_unused]] const std::string &proxyPublicKey,
                                   [[maybe_unused]] const std::string &proxyEndpoint,
                                   [[maybe_unused]] const std::chrono::milliseconds wallTime)
{
    // NETCOM_STUB
    return {};
}

bool enrolDevice([[maybe_unused]] const KeyStore::KeyStore &keyStore,
                 [[maybe_unused]] const std::string &allowListPath,
                 [[maybe_unused]] const std::string &deviceName,
                 [[maybe_unused]] std::string &publicKey,
                 [[maybe_unused]] std::string &errorText)
{
    // NETCOM_STUB
    return false;
}

bool revokeDevice([[maybe_unused]] const std::string &allowListPath,
                  [[maybe_unused]] const std::string &deviceName,
                  [[maybe_unused]] const std::string &publicKey,
                  [[maybe_unused]] size_t &removedCount,
                  [[maybe_unused]] std::string &errorText)
{
    // NETCOM_STUB
    return false;
}

FleetSecurity::FleetSecurity(const std::string &allowListPath)
    : allowListPath(allowListPath)
    , allowListText()
    , allowListEntries()
    , topicAccessTable()
{
    // NETCOM_STUB
}

bool FleetSecurity::parse([[maybe_unused]] const std::string &allowListText,
                          [[maybe_unused]] std::string &errorText)
{
    // NETCOM_STUB
    return false;
}

bool FleetSecurity::reload([[maybe_unused]] bool &changed, [[maybe_unused]] std::string &errorText)
{
    // NETCOM_STUB
    return false;
}

AccessPolicy::AccessPolicy FleetSecurity::getAccessPolicy() const
{
    // NETCOM_STUB
    return {};
}

std::shared_ptr<const TopicAccessTable::TopicAccessTable> FleetSecurity::getTopicAccessTable() const
{
    // NETCOM_STUB
    return {};
}

const std::vector<AllowListEntry> &FleetSecurity::getAllowListEntries() const
{
    // NETCOM_STUB
    return this->allowListEntries;
}

std::string FleetSecurity::getAllowListPath() const
{
    // NETCOM_STUB
    return {};
}

} // namespace netcom::FleetSecurity
