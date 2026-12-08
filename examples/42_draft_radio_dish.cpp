#include <cstdint>
#include <string>

#include <zmq.hpp>

#include "../apps/arena/include/ArenaMessages.h"
#include "../apps/arena/include/ArenaSettings.h"
#include "../apps/common/include/CommandLine.h"
#include "../apps/common/include/CommonSettings.h"
#include "../core/include/Utils.h"

/*
 * Main entry point of the executable.
 */
int main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    using namespace netcom;

    // the command line answers --help and a wrong command line by itself
    static constexpr uint64_t defaultSnapshotCount = 20;
    static constexpr uint64_t maximumSnapshotCount = 10000;
    CommandLine::CommandLine commandLine("netcom_example_42_draft_radio_dish", "");
    commandLine.addNumberOption("--snapshots",
                                "N",
                                "room snapshots that the RADIO sends to the DISH",
                                defaultSnapshotCount,
                                1,
                                maximumSnapshotCount);
    commandLine.addNumberOption("--port",
                                "PORT",
                                "UDP port of the DISH on the loopback address",
                                5596,
                                1024,
                                65535);
    int commandLineExitCode = 0;
    if (!commandLine.parse(argc, argv, commandLineExitCode)) {
        return commandLineExitCode;
    }

    // NETCOM_STUB
    Utils::logWarning("netcom_example_42_draft_radio_dish is not implemented yet");
    return CommonSettings::FAILED_EXIT_CODE;
}
