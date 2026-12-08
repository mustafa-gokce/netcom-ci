#include <cstdint>
#include <string>

#include "../../../core/include/HostClock.h"
#include "../../../core/include/Utils.h"
#include "../../../transport/include/Context.h"
#include "../../common/include/CommandLine.h"
#include "../../common/include/CommonSettings.h"
#include "../../common/include/ProgramRunner.h"
#include "../include/FleetSettings.h"

/*
 * Add the options of the program to its command line.
 */
void addOptions(netcom::CommandLine::CommandLine &commandLine);

/*
 * Run the program with its parsed command line and get its exit code.
 */
[[nodiscard]] int run(const netcom::CommandLine::CommandLine &commandLine);

/*
 * Main entry point of the executable.
 */
int main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    using namespace netcom;

    // command line must be valid, the usage text and the version answer on the standard output
    const std::string versionText = std::string(APP_VERSION_STRING) + " (" + APP_GIT_HASH + ")";
    CommandLine::CommandLine commandLine("netcom_fleet_devices", versionText);
    addOptions(commandLine);
    int exitCode = 0;
    if (!commandLine.parse(argc, argv, exitCode)) {
        return exitCode;
    }

    // run the program
    return run(commandLine);
}

void addOptions(netcom::CommandLine::CommandLine &commandLine)
{
    using namespace netcom;

    // the control command of a running fleet stands outside the options
    static constexpr size_t maximumArgumentCount = 4;
    commandLine.setArguments("[control DEVICE rate N]", 0, maximumArgumentCount);

    // the simulated fleet
    commandLine.addNumberOption("--devices",
                                "N",
                                "simulated devices of the process",
                                FleetSettings::DEFAULT_DEVICE_COUNT,
                                1,
                                FleetSettings::MAXIMUM_DEVICE_COUNT);
    commandLine.addNumberOption("--sensors",
                                "N",
                                "sensors of every device",
                                FleetSettings::DEFAULT_SENSOR_COUNT,
                                1,
                                FleetSettings::MAXIMUM_SENSOR_COUNT);
    commandLine.addNumberOption("--sites",
                                "N",
                                "sites that the devices spread over",
                                FleetSettings::DEFAULT_SITE_COUNT,
                                1,
                                FleetSettings::MAXIMUM_SITE_COUNT);
    commandLine.addNumberOption("--first-site",
                                "N",
                                "number of the first site, so that several processes share a fleet",
                                1,
                                1,
                                FleetSettings::MAXIMUM_SITE_COUNT);
    commandLine.addNumberOption("--rate",
                                "N",
                                "samples per second of every sensor",
                                FleetSettings::DEFAULT_SAMPLE_RATE,
                                1,
                                FleetSettings::MAXIMUM_SAMPLE_RATE);
    commandLine.addNumberOption("--seed",
                                "N",
                                "seed of the jitter, the bursts and the dropouts",
                                1,
                                0,
                                UINT32_MAX);
    commandLine.addNumberOption("--burst-chance",
                                "N",
                                "chance of a burst per device and second in per mille",
                                FleetSettings::BURST_CHANCE_PER_MILLE,
                                0,
                                1000);
    commandLine.addNumberOption("--dropout-chance",
                                "N",
                                "chance of a dropout per device and second in per mille",
                                FleetSettings::DROPOUT_CHANCE_PER_MILLE,
                                0,
                                1000);
    commandLine.addTextOption("--firmware",
                              "VERSION",
                              "firmware version that every device starts with",
                              "1.0.0");

    // the live and durable paths
    commandLine.addTextOption(
        "--live",
        "ENDPOINTS",
        "ingest XSUB of every proxy node, comma separated, a device uses one by shard, "
        "empty for none",
        "tcp://127.0.0.1:" + std::to_string(FleetSettings::PROXY_INGEST_PORT));
    commandLine.addTextOption(
        "--bind",
        "ENDPOINT",
        "endpoint that the live PUB binds as well, for subscribers without a proxy, only "
        "with one proxy node, empty for none",
        "tcp://127.0.0.1:" + std::to_string(FleetSettings::DEVICES_LIVE_PORT));
    commandLine.addTextOption("--durable",
                              "ENDPOINTS",
                              "durable PULL of every proxy node, comma separated, empty for none",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::PROXY_DURABLE_INGEST_PORT));
    commandLine.addTextOption("--layout",
                              "LAYOUT",
                              "layout of the durable batches",
                              "column",
                              {"row", "column"});
    commandLine.addTextOption("--number",
                              "TYPE",
                              "number type of the columns, auto takes that of each sensor",
                              "auto",
                              {"auto", "float32", "float64", "int16", "int32"});
    commandLine.addFlag("--print-sizes",
                        "print the bytes per sample of every layout and number type beside JSON");

    // the registry, the commands and the rollout
    commandLine.addTextOption("--presence",
                              "ENDPOINT",
                              "presence PULL of the registry, empty for none",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::CACHE_PRESENCE_PORT));
    commandLine.addTextOption(
        "--command",
        "ENDPOINT",
        "endpoint that the command ROUTER binds, and that the control command connects to",
        "tcp://127.0.0.1:" + std::to_string(FleetSettings::DEVICES_COMMAND_PORT));
    commandLine.addTextOption("--rollout",
                              "ENDPOINT",
                              "ROUTER of the rollout server, empty for none",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::ADMIN_ROLLOUT_PORT));
    commandLine.addTextOption("--announce",
                              "ENDPOINT",
                              "public XPUB of the proxy for the manifests, empty for none",
                              "tcp://127.0.0.1:" + std::to_string(FleetSettings::PROXY_PUBLIC_PORT));

    // the secured mode
    commandLine.addTextOption(
        "--keys",
        "DIR",
        "key files of every device and the public key of the proxy, one socket and key "
        "per device",
        "");
    commandLine.addNumberOption("--duration",
                                "SECONDS",
                                "seconds to run, 0 until a stop",
                                0,
                                0,
                                UINT32_MAX);
    ProgramRunner::addControlOption(commandLine,
                                    "tcp://127.0.0.1:"
                                        + std::to_string(FleetSettings::DEVICES_CONTROL_PORT));
    commandLine.addNote("a control command sends a rate change to a running fleet, such as:");
    commandLine.addNote("  netcom_fleet_devices control site1.dev0007 rate 10");
}

int run([[maybe_unused]] const netcom::CommandLine::CommandLine &commandLine)
{
    using namespace netcom;

    // NETCOM_STUB
    Utils::printErrorLine("netcom_fleet_devices: not built yet (NETCOM_STUB)");
    return CommonSettings::FAILED_EXIT_CODE;
}
