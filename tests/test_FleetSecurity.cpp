#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../apps/fleet/include/FleetSecurity.h"
#include "../apps/fleet/include/FleetSettings.h"
#include "../security/include/AccessPolicy.h"

using namespace std::chrono_literals;
using namespace netcom;

class TestFleetSecurity
{
public:
    /*
     * Fleet security test fixture: allow-list texts and the directory that CMake creates for files.
     */
    TestFleetSecurity()
        : directory(NETCOM_TEST_FLEET_DIRECTORY)
    {}
    ~TestFleetSecurity() = default;

    // delete copy and move operators
    TestFleetSecurity(const TestFleetSecurity &other) = delete;
    TestFleetSecurity &operator=(const TestFleetSecurity &other) = delete;
    TestFleetSecurity(TestFleetSecurity &&other) noexcept = delete;
    TestFleetSecurity &operator=(TestFleetSecurity &&other) noexcept = delete;

protected:
    const std::string directory; // directory of the key files and the allow-list, it exists
};

TEST_CASE_METHOD(TestFleetSecurity,
                 "The allow-list builds one ZAP domain per socket with the key names as User-Ids",
                 "[FleetSecurity][.][testAccessPolicy]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetSecurity,
                 "Devices, gateways and consumers get the prefixes of their lines",
                 "[FleetSecurity][.][testTopicAccessTable]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetSecurity,
                 "A line that does not parse keeps the last good configuration",
                 "[FleetSecurity][.][testParseError]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetSecurity,
                 "Reload takes a changed file and ignores an unchanged one",
                 "[FleetSecurity][.][testReload]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetSecurity,
                 "Enrolment writes the key pair, the line and a record without the secret key",
                 "[FleetSecurity][.][testEnrolment]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetSecurity,
                 "Two keys of one device work during a rotation, revoke ends the old one",
                 "[FleetSecurity][.][testRotationOverlap]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetSecurity,
                 "Revoke removes every line of a device",
                 "[FleetSecurity][.][testRevoke]")
{
    // NETCOM_STUB
    REQUIRE(false);
}

TEST_CASE_METHOD(TestFleetSecurity,
                 "A revoked device fails the handshake with the reloaded policy",
                 "[FleetSecurity][.][testRevokedHandshake]")
{
    // NETCOM_STUB
    REQUIRE(false);
}
