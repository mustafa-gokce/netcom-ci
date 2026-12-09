#ifndef NETCOM_ENDPOINT_H
#define NETCOM_ENDPOINT_H

#include <cstdint>
#include <string>
#include <string_view>

#include "../include/Definitions.h"

namespace netcom::Endpoint {

/*
 * Get the TCP endpoint of an address and a port.
 * An IPv6 address stands in brackets.
 */
[[nodiscard]] std::string getTcpEndpoint(std::string_view address, uint16_t port);

/*
 * Get the TCP endpoint of an address with the wildcard port, which the system picks on bind.
 */
[[nodiscard]] std::string getTcpWildcardEndpoint(std::string_view address);

/*
 * Get the in-process endpoint of a name.
 */
[[nodiscard]] std::string getInprocEndpoint(std::string_view name);

/*
 * Get the inter-process endpoint of a socket file path.
 */
[[nodiscard]] std::string getIpcEndpoint(std::string_view path);

/*
 * Check whether a text is a TCP endpoint with a host and a port from 1 to 65535 or the wildcard port.
 * An IPv6 host must stand in brackets.
 */
[[nodiscard]] bool isTcpEndpoint(std::string_view text);

/*
 * Check whether a text is an in-process endpoint with a name.
 */
[[nodiscard]] bool isInprocEndpoint(std::string_view text);

/*
 * Get the UDP endpoint of an address and a port, a DISH or a DGRAM binds it and a RADIO connects to it.
 * The wildcard address * binds every interface, udp:// has no wildcard port in libzmq 4.3.5.
 */
[[nodiscard]] std::string getUdpEndpoint(std::string_view address, uint16_t port);

/*
 * Get the multicast endpoint of a UDP, PGM or EPGM transport: the interface, a semicolon, the group and the port.
 * An empty interface leaves the interface out, which UDP accepts and which follows the multicast route of the system.
 * PGM and EPGM need the IPv4 address of the interface, OpenPGM refuses a name such as lo and an empty interface.
 * Get an empty text for such a PGM interface and for every other transport.
 */
[[nodiscard]] std::string getMulticastEndpoint(Definitions::TransportType transportType,
                                               std::string_view interface,
                                               std::string_view group,
                                               uint16_t port);

/*
 * Get the NORM endpoint of a node id, an interface, a group and a port.
 * The node id comes first with a comma, node id zero leaves it out and lets NORM pick one.
 * An empty interface leaves the interface out.
 */
[[nodiscard]] std::string getNormEndpoint(uint32_t nodeId,
                                          std::string_view interface,
                                          std::string_view group,
                                          uint16_t port);

/*
 * Check whether a text is a UDP, PGM, EPGM or NORM endpoint with an IPv4 multicast group from 224.0.0.0/4 and a port.
 */
[[nodiscard]] bool isMulticastEndpoint(std::string_view text);

/*
 * Get the transport of an endpoint by its scheme, UNKNOWN for a scheme that libzmq 4.3.5 does not know.
 */
[[nodiscard]] Definitions::TransportType getTransportType(std::string_view text);

} // namespace netcom::Endpoint

#endif // NETCOM_ENDPOINT_H
