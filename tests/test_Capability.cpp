#include <cstring>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include <sodium.h>
#include <zmq.h>

#include "../core/include/Definitions.h"

using namespace netcom;

class TestCapability
{
public:
    /*
     * Capability test fixture.
     */
    TestCapability() = default;
    ~TestCapability() = default;

    /*
     * Get whether libzmq was built with a capability.
     */
    [[nodiscard]] static bool getCapability(const std::string &capability)
    {
        // expose whether the capability is built in
        return zmq_has(capability.c_str()) == 1;
    }

    // delete copy and move operators
    TestCapability(const TestCapability &other) = delete;
    TestCapability &operator=(const TestCapability &other) = delete;
    TestCapability(TestCapability &&other) noexcept = delete;
    TestCapability &operator=(TestCapability &&other) noexcept = delete;
};

TEST_CASE_METHOD(TestCapability, "Linked libzmq is the pinned version", "[Capability][testVersion]")
{
    // get the version of the linked library
    int major = 0;
    int minor = 0;
    int patch = 0;
    zmq_version(&major, &minor, &patch);

    // check the version of the pinned submodule
    REQUIRE(major == 4);
    REQUIRE(minor == 3);
    REQUIRE(patch == 5);
}

TEST_CASE_METHOD(TestCapability, "Linked libzmq has CURVE security", "[Capability][testCurve]")
{
    // check the CURVE mechanism
    REQUIRE(getCapability("curve"));
}

TEST_CASE_METHOD(TestCapability,
                 "CURVE key pair has keys of the Z85 text size",
                 "[Capability][testCurveKeyPair]")
{
    // create a key pair with room for the terminating zero
    std::vector<char> publicKey(Definitions::CURVE_KEY_TEXT_SIZE + 1, '\0');
    std::vector<char> secretKey(Definitions::CURVE_KEY_TEXT_SIZE + 1, '\0');
    REQUIRE(zmq_curve_keypair(publicKey.data(), secretKey.data()) == 0);

    // check the sizes and that the keys differ
    REQUIRE(std::strlen(publicKey.data()) == Definitions::CURVE_KEY_TEXT_SIZE);
    REQUIRE(std::strlen(secretKey.data()) == Definitions::CURVE_KEY_TEXT_SIZE);
    REQUIRE_FALSE(publicKey == secretKey);
}

TEST_CASE_METHOD(TestCapability,
                 "Linked libzmq has inter-process sockets where the platform table expects them",
                 "[Capability][testIpc]")
{
    // check the inter-process transport against the platform
    REQUIRE(getCapability("ipc") == static_cast<bool>(NETCOM_TEST_EXPECTED_IPC));
}

TEST_CASE_METHOD(TestCapability,
                 "Linked libzmq has the draft API only in the draft API build",
                 "[Capability][testDraft]")
{
    // check the draft API against the build switch
    REQUIRE(getCapability("draft") == static_cast<bool>(NETCOM_TEST_EXPECTED_DRAFT));
}

TEST_CASE_METHOD(TestCapability,
                 "Linked libzmq has no multicast transport or mechanism that netcom does not use",
                 "[Capability][testUnusedCapabilities]")
{
    // check the transports and the mechanism that the build leaves out, TIPC follows the kernel
    REQUIRE_FALSE(getCapability("pgm"));
    REQUIRE_FALSE(getCapability("norm"));
    REQUIRE_FALSE(getCapability("gssapi"));
}

TEST_CASE_METHOD(TestCapability, "Linked libsodium initializes", "[Capability][testSodium]")
{
    // check the initialization, 1 means it was initialized before
    REQUIRE(sodium_init() >= 0);
}

TEST_CASE_METHOD(TestCapability,
                 "Capabilities of the build are reported",
                 "[Capability][testReport]")
{
    // get the version of the linked library
    int major = 0;
    int minor = 0;
    int patch = 0;
    zmq_version(&major, &minor, &patch);

    // report the capabilities for the platform table
    REQUIRE(sodium_init() >= 0);
    WARN("libzmq " << major << "." << minor << "." << patch << " curve=" << zmq_has("curve")
                   << " ipc=" << zmq_has("ipc") << " draft=" << zmq_has("draft") << " tipc="
                   << zmq_has("tipc") << " pgm=" << zmq_has("pgm") << " norm=" << zmq_has("norm")
                   << " gssapi=" << zmq_has("gssapi") << ", libsodium " << sodium_version_string()
                   << " random=" << randombytes_implementation_name());
}
