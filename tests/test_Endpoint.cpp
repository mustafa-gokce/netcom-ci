#include <cstdint>
#include <string>

#include <catch2/catch_all.hpp>

#include "../core/include/Definitions.h"
#include "../core/include/Endpoint.h"

using namespace netcom;

class TestEndpoint
{
public:
    /*
     * Endpoint test fixture.
     */
    TestEndpoint() = default;
    ~TestEndpoint() = default;

    // delete copy and move operators
    TestEndpoint(const TestEndpoint &other) = delete;
    TestEndpoint &operator=(const TestEndpoint &other) = delete;
    TestEndpoint(TestEndpoint &&other) noexcept = delete;
    TestEndpoint &operator=(TestEndpoint &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestEndpoint,
                 "TCP endpoints join the address and the port",
                 "[Endpoint][getTcpEndpoint]")
{
    // check names and IPv4 addresses
    REQUIRE(Endpoint::getTcpEndpoint("127.0.0.1", 5555) == "tcp://127.0.0.1:5555");
    REQUIRE(Endpoint::getTcpEndpoint("ledger.local", 1) == "tcp://ledger.local:1");
    REQUIRE(Endpoint::getTcpEndpoint("*", 65535) == "tcp://*:65535");

    // check IPv6 addresses in brackets
    REQUIRE(Endpoint::getTcpEndpoint("::1", 5555) == "tcp://[::1]:5555");
    REQUIRE(Endpoint::getTcpEndpoint("fe80::1", 80) == "tcp://[fe80::1]:80");
}

TEST_CASE_METHOD(TestEndpoint,
                 "TCP wildcard endpoints let the system pick the port",
                 "[Endpoint][getTcpWildcardEndpoint]")
{
    // check the loopback addresses
    REQUIRE(Endpoint::getTcpWildcardEndpoint("127.0.0.1") == "tcp://127.0.0.1:*");
    REQUIRE(Endpoint::getTcpWildcardEndpoint("::1") == "tcp://[::1]:*");
}

TEST_CASE_METHOD(TestEndpoint,
                 "In-process and inter-process endpoints carry their scheme",
                 "[Endpoint][getInprocEndpoint]")
{
    // check the in-process endpoints
    REQUIRE(Endpoint::getInprocEndpoint("workers") == "inproc://workers");
    REQUIRE(Endpoint::getInprocEndpoint("pipe-3") == "inproc://pipe-3");

    // check the inter-process endpoints
    REQUIRE(Endpoint::getIpcEndpoint("/tmp/netcom.ipc") == "ipc:///tmp/netcom.ipc");
    REQUIRE(Endpoint::getIpcEndpoint("netcom.ipc") == "ipc://netcom.ipc");
}

TEST_CASE_METHOD(TestEndpoint,
                 "Built TCP endpoints pass the TCP endpoint check",
                 "[Endpoint][testBuiltTcpEndpoints]")
{
    // check the endpoints of the builders
    REQUIRE(Endpoint::isTcpEndpoint(Endpoint::getTcpEndpoint("127.0.0.1", 5555)));
    REQUIRE(Endpoint::isTcpEndpoint(Endpoint::getTcpEndpoint("::1", 5555)));
    REQUIRE(Endpoint::isTcpEndpoint(Endpoint::getTcpWildcardEndpoint("127.0.0.1")));
    REQUIRE(Endpoint::isTcpEndpoint(Endpoint::getTcpWildcardEndpoint("::1")));
}

TEST_CASE_METHOD(TestEndpoint,
                 "TCP endpoint check accepts command lines",
                 "[Endpoint][isTcpEndpoint]")
{
    // check names, addresses and the wildcard port
    REQUIRE(Endpoint::isTcpEndpoint("tcp://127.0.0.1:5555"));
    REQUIRE(Endpoint::isTcpEndpoint("tcp://localhost:1"));
    REQUIRE(Endpoint::isTcpEndpoint("tcp://*:5555"));
    REQUIRE(Endpoint::isTcpEndpoint("tcp://eth0:5555"));
    REQUIRE(Endpoint::isTcpEndpoint("tcp://ledger-1.example.com:65535"));
    REQUIRE(Endpoint::isTcpEndpoint("tcp://[::1]:5555"));
    REQUIRE(Endpoint::isTcpEndpoint("tcp://[fe80::1:2]:*"));
    REQUIRE(Endpoint::isTcpEndpoint("tcp://127.0.0.1:*"));
}

TEST_CASE_METHOD(TestEndpoint,
                 "TCP endpoint check rejects broken endpoints",
                 "[Endpoint][isTcpEndpoint]")
{
    // check missing parts
    REQUIRE_FALSE(Endpoint::isTcpEndpoint(""));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://127.0.0.1"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://127.0.0.1:"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://:5555"));

    // check ports out of range or not decimal
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://127.0.0.1:0"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://127.0.0.1:65536"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://127.0.0.1:0x10"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://127.0.0.1:-1"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://127.0.0.1:55 55"));

    // check broken hosts
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://[::1:5555"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://[]:5555"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://[local]:5555"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("tcp://local host:5555"));

    // check other schemes
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("udp://127.0.0.1:5555"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("TCP://127.0.0.1:5555"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("inproc://workers"));
    REQUIRE_FALSE(Endpoint::isTcpEndpoint("127.0.0.1:5555"));
}

TEST_CASE_METHOD(TestEndpoint,
                 "In-process endpoint check needs a name",
                 "[Endpoint][isInprocEndpoint]")
{
    // check the accepted endpoints
    REQUIRE(Endpoint::isInprocEndpoint("inproc://workers"));
    REQUIRE(Endpoint::isInprocEndpoint(Endpoint::getInprocEndpoint("pipe")));

    // check the rejected endpoints
    REQUIRE_FALSE(Endpoint::isInprocEndpoint(""));
    REQUIRE_FALSE(Endpoint::isInprocEndpoint("inproc://"));
    REQUIRE_FALSE(Endpoint::isInprocEndpoint("inproc:/workers"));
    REQUIRE_FALSE(Endpoint::isInprocEndpoint("tcp://127.0.0.1:5555"));
    REQUIRE_FALSE(Endpoint::isInprocEndpoint("ipc://workers"));
}

TEST_CASE_METHOD(TestEndpoint,
                 "UDP endpoints join the address and the port",
                 "[Endpoint][getUdpEndpoint]")
{
    // check an address, a name and the wildcard address
    REQUIRE(Endpoint::getUdpEndpoint("127.0.0.1", 5541) == "udp://127.0.0.1:5541");
    REQUIRE(Endpoint::getUdpEndpoint("lo", 5541) == "udp://lo:5541");
    REQUIRE(Endpoint::getUdpEndpoint("*", 5541) == "udp://*:5541");
}

TEST_CASE_METHOD(TestEndpoint,
                 "Multicast endpoints put the interface before the group",
                 "[Endpoint][getMulticastEndpoint]")
{
    // check UDP with an address, a name and without an interface
    REQUIRE(Endpoint::getMulticastEndpoint(Definitions::TransportType::UDP,
                                           "127.0.0.1",
                                           "239.192.20.1",
                                           5540)
            == "udp://127.0.0.1;239.192.20.1:5540");
    REQUIRE(
        Endpoint::getMulticastEndpoint(Definitions::TransportType::UDP, "lo", "239.192.20.1", 5540)
        == "udp://lo;239.192.20.1:5540");
    REQUIRE(Endpoint::getMulticastEndpoint(Definitions::TransportType::UDP, "", "239.192.20.1", 5540)
            == "udp://239.192.20.1:5540");

    // check PGM and EPGM with the address of the interface
    REQUIRE(Endpoint::getMulticastEndpoint(Definitions::TransportType::EPGM,
                                           "127.0.0.1",
                                           "239.192.20.3",
                                           5546)
            == "epgm://127.0.0.1;239.192.20.3:5546");
    REQUIRE(Endpoint::getMulticastEndpoint(Definitions::TransportType::PGM,
                                           "10.9.0.1",
                                           "239.192.20.3",
                                           5546)
            == "pgm://10.9.0.1;239.192.20.3:5546");
}

TEST_CASE_METHOD(TestEndpoint,
                 "Multicast endpoints of PGM refuse an interface name and other transports",
                 "[Endpoint][getMulticastEndpoint]")
{
    // check the interfaces that OpenPGM refuses
    REQUIRE(
        Endpoint::getMulticastEndpoint(Definitions::TransportType::EPGM, "lo", "239.192.20.3", 5546)
            .empty());
    REQUIRE(Endpoint::getMulticastEndpoint(Definitions::TransportType::PGM, "", "239.192.20.3", 5546)
                .empty());
    REQUIRE(Endpoint::getMulticastEndpoint(Definitions::TransportType::EPGM,
                                           "127.0.0.256",
                                           "239.192.20.3",
                                           5546)
                .empty());

    // check the transports that have no such endpoint
    REQUIRE(Endpoint::getMulticastEndpoint(Definitions::TransportType::TCP,
                                           "127.0.0.1",
                                           "239.192.20.1",
                                           5540)
                .empty());
    REQUIRE(
        Endpoint::getMulticastEndpoint(Definitions::TransportType::NORM, "lo", "239.192.20.4", 5547)
            .empty());
}

TEST_CASE_METHOD(TestEndpoint,
                 "NORM endpoints put the node id before the interface",
                 "[Endpoint][getNormEndpoint]")
{
    // check a node id, node id zero and an endpoint without an interface
    REQUIRE(Endpoint::getNormEndpoint(7, "lo", "239.192.20.4", 5547)
            == "norm://7,lo;239.192.20.4:5547");
    REQUIRE(Endpoint::getNormEndpoint(0, "lo", "239.192.20.4", 5547)
            == "norm://lo;239.192.20.4:5547");
    REQUIRE(Endpoint::getNormEndpoint(0, "", "239.192.20.4", 5547) == "norm://239.192.20.4:5547");
}

TEST_CASE_METHOD(TestEndpoint,
                 "Multicast endpoint check accepts every multicast transport with a group",
                 "[Endpoint][isMulticastEndpoint]")
{
    // check the built endpoints
    REQUIRE(Endpoint::isMulticastEndpoint(
        Endpoint::getMulticastEndpoint(Definitions::TransportType::UDP,
                                       "127.0.0.1",
                                       "239.192.20.1",
                                       5540)));
    REQUIRE(Endpoint::isMulticastEndpoint(
        Endpoint::getMulticastEndpoint(Definitions::TransportType::EPGM,
                                       "127.0.0.1",
                                       "239.192.20.3",
                                       5546)));
    REQUIRE(Endpoint::isMulticastEndpoint(Endpoint::getNormEndpoint(7, "lo", "239.192.20.4", 5547)));

    // check the edges of 224.0.0.0/4 and the forms without an interface
    REQUIRE(Endpoint::isMulticastEndpoint("udp://224.0.0.1:5540"));
    REQUIRE(Endpoint::isMulticastEndpoint("udp://239.255.255.255:5540"));
    REQUIRE(Endpoint::isMulticastEndpoint("norm://7,239.192.20.4:5547"));
    REQUIRE(Endpoint::isMulticastEndpoint("pgm://10.9.0.1;239.192.20.3:65535"));
}

TEST_CASE_METHOD(TestEndpoint,
                 "Multicast endpoint check rejects unicast and broken endpoints",
                 "[Endpoint][isMulticastEndpoint]")
{
    // check unicast groups and the edges outside 224.0.0.0/4
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("udp://127.0.0.1:5541"));
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("udp://223.255.255.255:5540"));
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("udp://240.0.0.1:5540"));
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("udp://*:5540"));

    // check broken groups and ports
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("udp://239.192.20:5540"));
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("udp://239.192.20.1.1:5540"));
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("udp://239.192.20.256:5540"));
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("udp://239.192.20.1:0"));
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("udp://239.192.20.1:65536"));
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("udp://239.192.20.1"));

    // check the transports that do not multicast
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("tcp://239.192.20.1:5540"));
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint("ws://239.192.20.1:5540"));
    REQUIRE_FALSE(Endpoint::isMulticastEndpoint(""));
}

TEST_CASE_METHOD(TestEndpoint,
                 "Transport of an endpoint follows its scheme",
                 "[Endpoint][getTransportType]")
{
    // check every scheme of libzmq 4.3.5
    REQUIRE(Endpoint::getTransportType("tcp://127.0.0.1:5555") == Definitions::TransportType::TCP);
    REQUIRE(Endpoint::getTransportType("inproc://workers") == Definitions::TransportType::INPROC);
    REQUIRE(Endpoint::getTransportType("ipc:///tmp/netcom.ipc") == Definitions::TransportType::IPC);
    REQUIRE(Endpoint::getTransportType("udp://127.0.0.1:5541") == Definitions::TransportType::UDP);
    REQUIRE(Endpoint::getTransportType("pgm://10.9.0.1;239.192.20.3:5546")
            == Definitions::TransportType::PGM);
    REQUIRE(Endpoint::getTransportType("epgm://127.0.0.1;239.192.20.3:5546")
            == Definitions::TransportType::EPGM);
    REQUIRE(Endpoint::getTransportType("norm://7,lo;239.192.20.4:5547")
            == Definitions::TransportType::NORM);
    REQUIRE(Endpoint::getTransportType("ws://127.0.0.1:5549/netcom")
            == Definitions::TransportType::WS);
    REQUIRE(Endpoint::getTransportType("wss://localhost:5551/netcom")
            == Definitions::TransportType::WSS);
    REQUIRE(Endpoint::getTransportType("tipc://{5552,0,0}") == Definitions::TransportType::TIPC);
    REQUIRE(Endpoint::getTransportType("vmci://1:5552") == Definitions::TransportType::VMCI);

    // check schemes that libzmq 4.3.5 does not know
    REQUIRE(Endpoint::getTransportType("vsock://1:5552") == Definitions::TransportType::UNKNOWN);
    REQUIRE(Endpoint::getTransportType("TCP://127.0.0.1:5555")
            == Definitions::TransportType::UNKNOWN);
    REQUIRE(Endpoint::getTransportType("127.0.0.1:5555") == Definitions::TransportType::UNKNOWN);
}
