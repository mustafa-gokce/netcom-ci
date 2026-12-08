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
    CommandLine::CommandLine commandLine("netcom_fleet_recorder", versionText);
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

    // the mode stands outside the options
    commandLine.setArguments("record|replay", 1, 1);

    // the recording
    commandLine.addTextOption("--directory", "DIR", "directory of the recording, it must exist", "");
    commandLine
        .addTextOption("--source",
                       "ENDPOINTS",
                       "durable outputs of the proxy nodes that record pulls from, comma separated",
                       "tcp://127.0.0.1:"
                           + std::to_string(FleetSettings::PROXY_DURABLE_OUTPUT_PORT));
    commandLine.addTextOption("--rotate",
                              "SIZE",
                              "bytes after which the journal rotates, with K or M",
                              "10M");

    // the replay
    commandLine.addNumberOption("--speed",
                                "N",
                                "replay speed, 1 for the original pace, 0 as fast as possible",
                                1,
                                0,
                                FleetSettings::MAXIMUM_REPLAY_SPEED);
    commandLine
        .addTextOption("--publish",
                       "ENDPOINT",
                       "ingest XSUB that replay publishes the samples to, empty to only count them",
                       "");
    ProgramRunner::addControlOption(commandLine,
                                    "tcp://127.0.0.1:"
                                        + std::to_string(FleetSettings::RECORDER_CONTROL_PORT));
}

int run([[maybe_unused]] const netcom::CommandLine::CommandLine &commandLine)
{
    using namespace netcom;

    // NETCOM_STUB
    Utils::printErrorLine("netcom_fleet_recorder: not built yet (NETCOM_STUB)");
    return CommonSettings::FAILED_EXIT_CODE;
}
