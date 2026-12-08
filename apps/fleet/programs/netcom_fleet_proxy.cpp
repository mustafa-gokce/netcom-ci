#include <cstdint>
#include <string>

#include "../../../core/include/HostClock.h"
#include "../../../core/include/Utils.h"
#include "../../../transport/include/Context.h"
#include "../../common/include/CommandLine.h"
#include "../../common/include/CommonSettings.h"
#include "../../common/include/ProgramRunner.h"
#include "../include/FleetDefinitions.h"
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
    CommandLine::CommandLine commandLine("netcom_fleet_proxy", versionText);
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

    // the ingest tier
    commandLine
        .addTextOption("--mode",
                       "MODE",
                       "steerable runs the Proxy of netcom, metrics the IngestProxy with counters",
                       "metrics",
                       {"steerable", "metrics"});
    commandLine.addTextOption("--ingest",
                              "ENDPOINT",
                              "XSUB that the devices publish to",
                              "tcp://127.0.0.1:" + std::to_string(FleetSettings::PROXY_INGEST_PORT));
    commandLine.addTextOption("--public",
                              "ENDPOINT",
                              "XPUB of the dashboards, the cache and the analytics",
                              "tcp://127.0.0.1:" + std::to_string(FleetSettings::PROXY_PUBLIC_PORT));
    commandLine.addTextOption("--alerter",
                              "ENDPOINT",
                              "lossless XPUB of the alerter, empty for none",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::PROXY_ALERTER_PORT));
    commandLine.addTextOption("--capture",
                              "ENDPOINT",
                              "capture PUB of the steerable mode, empty for none",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::PROXY_CAPTURE_PORT));
    commandLine.addTextOption("--durable-input",
                              "ENDPOINT",
                              "PULL that the devices push batches to, empty for no durable path",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::PROXY_DURABLE_INGEST_PORT));
    commandLine.addTextOption("--durable-output",
                              "ENDPOINT",
                              "PUSH that the recorders pull batches from",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::PROXY_DURABLE_OUTPUT_PORT));
    commandLine.addTextOption("--legacy",
                              "ENDPOINT",
                              "STREAM endpoint of the legacy gateway, empty for none",
                              "");
    commandLine.addTextOption(
        "--upstream",
        "ENDPOINT",
        "XSUB of a central proxy that this regional proxy forwards to, empty for none",
        "");
    commandLine.addNumberOption("--node",
                                "N",
                                "proxy node, adds the node port offset times N to every port",
                                0,
                                0,
                                FleetSettings::MAXIMUM_PROXY_NODE);
    commandLine.addNumberOption("--prefix-depth",
                                "N",
                                "topic levels of a counted prefix",
                                FleetSettings::DEFAULT_PREFIX_DEPTH,
                                1,
                                FleetDefinitions::TOPIC_LEVEL_COUNT);
    commandLine
        .addNumberOption("--interval",
                         "SECONDS",
                         "seconds between two lines of the per-prefix rates of the metrics mode",
                         1,
                         1,
                         3600);

    // the secured mode
    commandLine.addTextOption("--keys", "DIR", "key pair of the proxy, empty for no CURVE", "");
    commandLine
        .addTextOption("--allow-list",
                       "FILE",
                       "allow-list of the devices and the consumers, read again when it changes",
                       "");
    ProgramRunner::addControlOption(commandLine,
                                    "tcp://127.0.0.1:"
                                        + std::to_string(FleetSettings::PROXY_CONTROL_PORT));
}

int run([[maybe_unused]] const netcom::CommandLine::CommandLine &commandLine)
{
    using namespace netcom;

    // NETCOM_STUB
    Utils::printErrorLine("netcom_fleet_proxy: not built yet (NETCOM_STUB)");
    return CommonSettings::FAILED_EXIT_CODE;
}
