#include "../include/Endpoint.h"

#include "../include/Definitions.h"
#include "../include/Utils.h"

namespace netcom::Endpoint {

namespace {

/*
 * Check whether a text starts with a prefix.
 */
[[nodiscard]] bool isPrefixed(const std::string_view text, const std::string_view prefix)
{
    // expose whether the text starts with the prefix
    return text.size() >= prefix.size() && text.substr(0, prefix.size()) == prefix;
}

/*
 * Check whether a host of a TCP endpoint is a name, an IPv4 address or an IPv6 address in brackets.
 */
[[nodiscard]] bool isTcpHost(const std::string_view host)
{
    // host must not be empty
    if (host.empty()) {
        return false;
    }

    // check an IPv6 address in brackets
    static constexpr size_t bracketCount = 2;
    static constexpr std::string_view ipv6Characters = "0123456789ABCDEFabcdef:.";
    if (host.front() == '[') {
        // address must close its bracket
        if (host.size() < bracketCount || host.back() != ']') {
            return false;
        }

        // expose whether the address holds only IPv6 characters with a colon
        const std::string_view address = host.substr(1, host.size() - bracketCount);
        return address.find(':') != std::string_view::npos
               && address.find_first_not_of(ipv6Characters) == std::string_view::npos;
    }

    // expose whether a name or an IPv4 address holds only its characters
    static constexpr std::string_view nameCharacters
        = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz.-_*";
    return host.find_first_not_of(nameCharacters) == std::string_view::npos;
}

/*
 * Get the host text of an address, an IPv6 address stands in brackets.
 */
[[nodiscard]] std::string getHostText(const std::string_view address)
{
    // put an IPv6 address in brackets
    if (address.find(':') != std::string_view::npos) {
        return "[" + std::string(address) + "]";
    }

    // expose a name or an IPv4 address as it is
    return std::string(address);
}

/*
 * Check whether a text is an IPv4 address of four decimal parts from 0 to 255 and get its first part.
 */
[[nodiscard]] bool getIpv4FirstPart(const std::string_view text, uint32_t &firstPart)
{
    // address must have four parts of one to three digits
    static constexpr size_t partCount = 4;
    static constexpr size_t maximumPartSize = 3;
    static constexpr uint32_t maximumPartValue = 255;
    static constexpr std::string_view decimalDigits = "0123456789";
    std::string_view rest = text;
    for (size_t partIndex = 0; partIndex < partCount; ++partIndex) {
        // part ends at the next dot, the last one at the end of the text
        const bool lastPart = partIndex + 1 == partCount;
        const size_t separatorIndex = lastPart ? rest.size() : rest.find('.');
        if (separatorIndex == std::string_view::npos || separatorIndex == 0
            || separatorIndex > maximumPartSize) {
            return false;
        }

        // part must be decimal and fit a byte
        const std::string_view part = rest.substr(0, separatorIndex);
        uint32_t partAsNumber = 0;
        if (part.find_first_not_of(decimalDigits) != std::string_view::npos
            || !Utils::parseUint32(part, partAsNumber) || partAsNumber > maximumPartValue) {
            return false;
        }

        // keep the first part and go on behind the dot
        if (partIndex == 0) {
            firstPart = partAsNumber;
        }
        rest = lastPart ? std::string_view() : rest.substr(separatorIndex + 1);
    }

    // address parsed successfully
    return true;
}

/*
 * Get the multicast endpoint of a scheme, an optional interface, a group and a port.
 */
[[nodiscard]] std::string getGroupEndpoint(const std::string_view scheme,
                                           const std::string_view interface,
                                           const std::string_view group,
                                           const uint16_t port)
{
    // an empty interface stays out
    std::string endpoint(scheme);
    if (!interface.empty()) {
        endpoint += std::string(interface) + std::string(Definitions::INTERFACE_SEPARATOR);
    }

    // expose the endpoint with the group and the port
    return endpoint + std::string(group) + ":" + std::to_string(port);
}

} // namespace

std::string getTcpEndpoint(const std::string_view address, const uint16_t port)
{
    // expose the endpoint of the host and the port
    return std::string(Definitions::TCP_ENDPOINT_PREFIX) + getHostText(address) + ":"
           + std::to_string(port);
}

std::string getTcpWildcardEndpoint(const std::string_view address)
{
    // expose the endpoint of the host and the wildcard port
    return std::string(Definitions::TCP_ENDPOINT_PREFIX) + getHostText(address) + ":"
           + std::string(Definitions::WILDCARD_PORT);
}

std::string getInprocEndpoint(const std::string_view name)
{
    // expose the endpoint of the name
    return std::string(Definitions::INPROC_ENDPOINT_PREFIX) + std::string(name);
}

std::string getIpcEndpoint(const std::string_view path)
{
    // expose the endpoint of the path
    return std::string(Definitions::IPC_ENDPOINT_PREFIX) + std::string(path);
}

bool isTcpEndpoint(const std::string_view text)
{
    // text must start with the TCP scheme
    if (!isPrefixed(text, Definitions::TCP_ENDPOINT_PREFIX)) {
        return false;
    }

    // address must end with a port behind a colon
    const std::string_view address = text.substr(Definitions::TCP_ENDPOINT_PREFIX.size());
    const size_t portSeparatorIndex = address.rfind(':');
    if (portSeparatorIndex == std::string_view::npos) {
        return false;
    }

    // host must be a name, an IPv4 address or an IPv6 address in brackets
    if (!isTcpHost(address.substr(0, portSeparatorIndex))) {
        return false;
    }

    // accept the wildcard port
    const std::string_view port = address.substr(portSeparatorIndex + 1);
    if (port == Definitions::WILDCARD_PORT) {
        return true;
    }

    // port must be a decimal number of 16 bits
    static constexpr std::string_view decimalDigits = "0123456789";
    uint16_t portAsNumber = 0;
    if (port.find_first_not_of(decimalDigits) != std::string_view::npos
        || !Utils::parseUint16(port, portAsNumber)) {
        return false;
    }

    // expose whether the port is not zero
    return portAsNumber > 0;
}

bool isInprocEndpoint(const std::string_view text)
{
    // expose whether the text holds a name behind the in-process scheme
    return isPrefixed(text, Definitions::INPROC_ENDPOINT_PREFIX)
           && text.size() > Definitions::INPROC_ENDPOINT_PREFIX.size();
}

std::string getUdpEndpoint(const std::string_view address, const uint16_t port)
{
    // expose the endpoint of the address and the port
    return std::string(Definitions::UDP_ENDPOINT_PREFIX) + std::string(address) + ":"
           + std::to_string(port);
}

std::string getMulticastEndpoint(const Definitions::TransportType transportType,
                                 const std::string_view interface,
                                 const std::string_view group,
                                 const uint16_t port)
{
    // UDP takes an interface by name, by address or none
    if (transportType == Definitions::TransportType::UDP) {
        return getGroupEndpoint(Definitions::UDP_ENDPOINT_PREFIX, interface, group, port);
    }

    // transport must be one of the two forms of PGM
    if (transportType != Definitions::TransportType::PGM
        && transportType != Definitions::TransportType::EPGM) {
        return {};
    }

    // OpenPGM needs the IPv4 address of the interface
    uint32_t firstPart = 0;
    if (!getIpv4FirstPart(interface, firstPart)) {
        return {};
    }

    // expose the endpoint of the scheme of the transport
    const std::string_view scheme = transportType == Definitions::TransportType::PGM
                                        ? Definitions::PGM_ENDPOINT_PREFIX
                                        : Definitions::EPGM_ENDPOINT_PREFIX;
    return getGroupEndpoint(scheme, interface, group, port);
}

std::string getNormEndpoint(const uint32_t nodeId,
                            const std::string_view interface,
                            const std::string_view group,
                            const uint16_t port)
{
    // node id zero leaves the choice to NORM
    if (nodeId == 0) {
        return getGroupEndpoint(Definitions::NORM_ENDPOINT_PREFIX, interface, group, port);
    }

    // expose the endpoint with the node id before the interface
    const std::string scheme = std::string(Definitions::NORM_ENDPOINT_PREFIX)
                               + std::to_string(nodeId)
                               + std::string(Definitions::NODE_ID_SEPARATOR);
    return getGroupEndpoint(scheme, interface, group, port);
}

bool isMulticastEndpoint(const std::string_view text)
{
    // transport must be one that multicasts
    const Definitions::TransportType transportType = getTransportType(text);
    if (transportType != Definitions::TransportType::UDP
        && transportType != Definitions::TransportType::PGM
        && transportType != Definitions::TransportType::EPGM
        && transportType != Definitions::TransportType::NORM) {
        return false;
    }

    // drop the scheme, the interface and the node id of NORM
    static constexpr std::string_view schemeSeparator = "://";
    std::string_view address = text.substr(text.find(schemeSeparator) + schemeSeparator.size());
    const size_t interfaceSeparatorIndex = address.rfind(Definitions::INTERFACE_SEPARATOR);
    if (interfaceSeparatorIndex != std::string_view::npos) {
        address = address.substr(interfaceSeparatorIndex + 1);
    }
    if (transportType == Definitions::TransportType::NORM
        && address.find(Definitions::NODE_ID_SEPARATOR) != std::string_view::npos) {
        address = address.substr(address.find(Definitions::NODE_ID_SEPARATOR) + 1);
    }

    // group must stand before a port of 1 to 65535
    static constexpr std::string_view decimalDigits = "0123456789";
    const size_t portSeparatorIndex = address.rfind(':');
    uint16_t portAsNumber = 0;
    if (portSeparatorIndex == std::string_view::npos
        || address.substr(portSeparatorIndex + 1).find_first_not_of(decimalDigits)
               != std::string_view::npos
        || !Utils::parseUint16(address.substr(portSeparatorIndex + 1), portAsNumber)
        || portAsNumber == 0) {
        return false;
    }

    // expose whether the group is an IPv4 address of 224.0.0.0/4
    static constexpr uint32_t firstMulticastPart = 224;
    static constexpr uint32_t lastMulticastPart = 239;
    uint32_t firstPart = 0;
    return getIpv4FirstPart(address.substr(0, portSeparatorIndex), firstPart)
           && firstPart >= firstMulticastPart && firstPart <= lastMulticastPart;
}

Definitions::TransportType getTransportType(const std::string_view text)
{
    // compare the text with the scheme of every transport of libzmq 4.3.5
    if (isPrefixed(text, Definitions::TCP_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::TCP;
    }
    if (isPrefixed(text, Definitions::INPROC_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::INPROC;
    }
    if (isPrefixed(text, Definitions::IPC_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::IPC;
    }
    if (isPrefixed(text, Definitions::UDP_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::UDP;
    }
    if (isPrefixed(text, Definitions::EPGM_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::EPGM;
    }
    if (isPrefixed(text, Definitions::PGM_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::PGM;
    }
    if (isPrefixed(text, Definitions::NORM_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::NORM;
    }
    if (isPrefixed(text, Definitions::WSS_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::WSS;
    }
    if (isPrefixed(text, Definitions::WS_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::WS;
    }
    if (isPrefixed(text, Definitions::TIPC_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::TIPC;
    }
    if (isPrefixed(text, Definitions::VMCI_ENDPOINT_PREFIX)) {
        return Definitions::TransportType::VMCI;
    }
    return Definitions::TransportType::UNKNOWN;
}

} // namespace netcom::Endpoint
