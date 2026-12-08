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
    CommandLine::CommandLine commandLine("netcom_fleet_admin", versionText);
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

    // the command and its device stand outside the options
    commandLine.setArguments("enrol|revoke|rollout [DEVICE]", 1, 2);

    // enrol and revoke
    commandLine.addTextOption("--keys",
                              "DIR",
                              "directory of the key files, it must exist",
                              "build/keys");
    commandLine.addTextOption("--allow-list",
                              "FILE",
                              "allow-list file of the fleet",
                              "build/keys/allow-list.txt");
    commandLine.addTextOption(
        "--public-key",
        "KEY",
        "public key of the line that revoke removes, empty for every line of the device",
        "");
    commandLine.addTextOption("--proxy",
                              "ENDPOINT",
                              "ingest endpoint of the proxy for the enrolment record",
                              "tcp://127.0.0.1:" + std::to_string(FleetSettings::PROXY_INGEST_PORT));

    // rollout
    commandLine.addTextOption("--image", "FILE", "firmware image of the rollout", "");
    commandLine.addTextOption("--firmware", "VERSION", "firmware version of the image", "2.1.0");
    commandLine.addTextOption("--plan",
                              "PLAN",
                              "waves of the rollout",
                              "canary:site1,waves:site2..site4");
    commandLine.addTextOption("--halt-at",
                              "PERCENT",
                              "failed devices of a wave that halt the rollout, such as 5%",
                              "5%");
    commandLine.addNumberOption("--rollout-id", "N", "id of the rollout", 1, 1, UINT32_MAX);
    commandLine.addNumberOption("--concurrency",
                                "N",
                                "devices that download at once",
                                FleetSettings::MAXIMUM_CONCURRENT_TRANSFERS,
                                1,
                                1000);
    commandLine.addTextOption("--rollout",
                              "ENDPOINT",
                              "ROUTER that the devices fetch from",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::ADMIN_ROLLOUT_PORT));
    commandLine.addTextOption("--announce",
                              "ENDPOINT",
                              "ingest XSUB of the proxy for the manifests, empty for none",
                              "tcp://127.0.0.1:" + std::to_string(FleetSettings::PROXY_INGEST_PORT));
    ProgramRunner::addControlOption(commandLine,
                                    "tcp://127.0.0.1:"
                                        + std::to_string(FleetSettings::ADMIN_CONTROL_PORT));
    commandLine.addNote("commands:");
    commandLine.addNote(
        "  enrol DEVICE    write a key pair, add it to the allow-list, print the record");
    commandLine.addNote("  revoke DEVICE   remove the lines of a device from the allow-list");
    commandLine.addNote(
        "  rollout         serve the image to the waves of the plan and report them");
}

int run([[maybe_unused]] const netcom::CommandLine::CommandLine &commandLine)
{
    using namespace netcom;

    // NETCOM_STUB
    Utils::printErrorLine("netcom_fleet_admin: not built yet (NETCOM_STUB)");
    return CommonSettings::FAILED_EXIT_CODE;
}
