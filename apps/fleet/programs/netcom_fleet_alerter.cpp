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
    CommandLine::CommandLine commandLine("netcom_fleet_alerter", versionText);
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

    // the rules and the feed
    commandLine.addTextOption("--rules",
                              "FILE",
                              "rules file of the alerter",
                              "apps/fleet/rules.txt");
    commandLine.addTextOption("--feed",
                              "ENDPOINT",
                              "lossless alerter XPUB of the proxy",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::PROXY_ALERTER_PORT));
    commandLine
        .addTextOption("--prefix",
                       "PREFIXES",
                       "prefixes of the subscription, comma separated, empty for every topic",
                       "");
    commandLine.addTextOption(
        "--keys",
        "DIR",
        "key pair of the alerter and the public key of the proxy, empty for no CURVE",
        "");
    commandLine.addNumberOption("--seed", "N", "seed of the backoff", 1, 0, UINT32_MAX);
    ProgramRunner::addControlOption(commandLine,
                                    "tcp://127.0.0.1:"
                                        + std::to_string(FleetSettings::ALERTER_CONTROL_PORT));
}

int run([[maybe_unused]] const netcom::CommandLine::CommandLine &commandLine)
{
    using namespace netcom;

    // NETCOM_STUB
    Utils::printErrorLine("netcom_fleet_alerter: not built yet (NETCOM_STUB)");
    return CommonSettings::FAILED_EXIT_CODE;
}
