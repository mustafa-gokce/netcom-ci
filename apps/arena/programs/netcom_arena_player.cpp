#include <cstdint>
#include <limits>
#include <string>

#include "../../../core/include/HostClock.h"
#include "../../../core/include/Utils.h"
#include "../../../transport/include/Context.h"
#include "../../common/include/CommandLine.h"
#include "../../common/include/CommonSettings.h"
#include "../include/ArenaSettings.h"
#include "../include/PlayerClient.h"

/*
 * Main entry point of the executable.
 */
int main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    using namespace netcom;

    // command line must be valid, the usage text and the version answer on the standard output
    const std::string versionText = std::string(APP_VERSION_STRING) + " (" + APP_GIT_HASH + ")";
    CommandLine::CommandLine commandLine("netcom_arena_player", versionText);
    commandLine.addTextOption("--room",
                              "ENDPOINT",
                              "command endpoint of a room node, joins it without a lobby",
                              "");
    commandLine.addTextOption("--lobby",
                              "ENDPOINT",
                              "lobby that places the player, used when --room is not given",
                              "tcp://127.0.0.1:5580");
    commandLine.addTextOption("--name",
                              "NAME",
                              "name of the player, 1 to 16 letters, digits, minus or underscore",
                              ArenaSettings::DEFAULT_PLAYER_NAME);
    commandLine.addNumberOption("--room-id",
                                "N",
                                "room of a join with --room, zero for any room of the node",
                                0,
                                0,
                                std::numeric_limits<uint32_t>::max());
    commandLine.addTextOption(
        "--keys",
        "DIRECTORY",
        "directory with the public keys arena_lobby and arena_room, an empty text uses no CURVE",
        "");
    commandLine.addTextOption(
        "--trace",
        "FILE",
        "CSV file of the true, received, predicted and rendered positions of every frame",
        "");
    commandLine.addFlag("--no-prediction", "draw the own player only where the room put it");
    commandLine.addFlag("--no-interpolation", "draw the others at the newest snapshot");
    commandLine.addFlag("--headless", "run without the terminal and print the state once a second");
    commandLine.addNumberOption("--seed",
                                "N",
                                "seed of the rejoin jitter",
                                1,
                                0,
                                std::numeric_limits<uint32_t>::max());
    commandLine.addNumberOption("--seconds",
                                "N",
                                "run time in seconds, zero runs until q, Ctrl-C or a give-up",
                                0,
                                0,
                                86400);
    commandLine.addNote("keys: arrows or w, a, s, d move, space or f fires, q leaves");
    int exitCode = 0;
    if (!commandLine.parse(argc, argv, exitCode)) {
        return exitCode;
    }

    // NETCOM_STUB
    Utils::logWarning("netcom_arena_player is not implemented yet");
    return CommonSettings::FAILED_EXIT_CODE;
}
