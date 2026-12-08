#include <cstdint>
#include <limits>
#include <string>

#include "../../../core/include/HostClock.h"
#include "../../../core/include/Utils.h"
#include "../../../transport/include/Context.h"
#include "../../common/include/CommandLine.h"
#include "../../common/include/CommonSettings.h"
#include "../../common/include/ProgramRunner.h"
#include "../include/ArenaSettings.h"
#include "../include/Lobby.h"

/*
 * Main entry point of the executable.
 */
int main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    using namespace netcom;

    // command line must be valid, the usage text and the version answer on the standard output
    const std::string versionText = std::string(APP_VERSION_STRING) + " (" + APP_GIT_HASH + ")";
    CommandLine::CommandLine commandLine("netcom_arena_lobby", versionText);
    commandLine.addTextOption("--endpoint",
                              "ENDPOINT",
                              "ROUTER of the players and the room nodes",
                              "tcp://127.0.0.1:5580");
    commandLine.addTextOption("--spectator-endpoint",
                              "ENDPOINT",
                              "spectator XPUB of the proxy, an empty text runs without spectators",
                              "tcp://127.0.0.1:5585");
    commandLine
        .addTextOption("--ticket-key",
                       "FILE",
                       "file with the ticket key, an empty text places open rooms without tickets",
                       "");
    commandLine.addTextOption(
        "--generate-ticket-key",
        "FILE",
        "write a new random ticket key to the file and exit, an existing file is refused",
        "");
    commandLine.addTextOption(
        "--keys",
        "DIRECTORY",
        "directory with the arena_lobby CURVE key pair, an empty text runs without CURVE",
        "");
    commandLine.addNumberOption("--room-size",
                                "N",
                                "players that the lobby places into one room",
                                ArenaSettings::ROOM_PLAYER_COUNT,
                                1,
                                ArenaSettings::MAXIMUM_PLAYERS_PER_ROOM);
    commandLine.addNumberOption("--seed",
                                "N",
                                "seed of the placement",
                                1,
                                0,
                                std::numeric_limits<uint32_t>::max());
    commandLine.addNumberOption("--seconds",
                                "N",
                                "run time in seconds, zero runs until a stop",
                                0,
                                0,
                                86400);
    ProgramRunner::addControlOption(commandLine, "tcp://127.0.0.1:5610");
    int exitCode = 0;
    if (!commandLine.parse(argc, argv, exitCode)) {
        return exitCode;
    }

    // NETCOM_STUB
    Utils::logWarning("netcom_arena_lobby is not implemented yet");
    return CommonSettings::FAILED_EXIT_CODE;
}
