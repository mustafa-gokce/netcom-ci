#include <cstdint>
#include <limits>
#include <string>

#include "../../../core/include/HostClock.h"
#include "../../../core/include/Utils.h"
#include "../../../transport/include/Context.h"
#include "../../common/include/CommandLine.h"
#include "../../common/include/CommonSettings.h"
#include "../include/ArenaSettings.h"
#include "../include/ReplayPlayer.h"

/*
 * Main entry point of the executable.
 */
int main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    using namespace netcom;

    // command line must be valid, the usage text and the version answer on the standard output
    const std::string versionText = std::string(APP_VERSION_STRING) + " (" + APP_GIT_HASH + ")";
    CommandLine::CommandLine commandLine("netcom_arena_replay", versionText);
    commandLine.setArguments("[FILE]", 0, 1);
    commandLine.addTextOption(
        "--golden",
        "CHECKSUM",
        "expected final checksum in eight hexadecimal digits, the exit code is 1 for another",
        "");
    commandLine.addFlag("--print-checksum",
                        "print only the final checksum, the line of a golden file");
    commandLine
        .addTextOption("--watch",
                       "ENDPOINT",
                       "spectator endpoint of a lobby or a room node to watch instead of a file",
                       "");
    commandLine.addNumberOption("--room-id",
                                "N",
                                "room to watch",
                                1,
                                1,
                                std::numeric_limits<uint32_t>::max());
    commandLine.addFlag("--view", "draw the replay or the watched room on the terminal");
    commandLine.addNumberOption("--speed", "PERCENT", "replay speed of --view", 100, 10, 1000);
    commandLine.addNumberOption("--seconds",
                                "N",
                                "watch time in seconds, zero runs until a stop",
                                0,
                                0,
                                86400);
    commandLine.addNote(
        "a file is replayed and checked, --watch shows a room through a conflated SUB");
    int exitCode = 0;
    if (!commandLine.parse(argc, argv, exitCode)) {
        return exitCode;
    }

    // NETCOM_STUB
    Utils::logWarning("netcom_arena_replay is not implemented yet");
    return CommonSettings::FAILED_EXIT_CODE;
}
