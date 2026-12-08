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
#include "../include/RoomServer.h"

/*
 * Main entry point of the executable.
 */
int main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    using namespace netcom;

    // command line must be valid, the usage text and the version answer on the standard output
    const std::string versionText = std::string(APP_VERSION_STRING) + " (" + APP_GIT_HASH + ")";
    CommandLine::CommandLine commandLine("netcom_arena_room", versionText);
    commandLine.addNumberOption("--node",
                                "N",
                                "number of the room node, node N adds N - 1 to every default port",
                                1,
                                1,
                                ArenaSettings::MAXIMUM_NODE_NUMBER);
    commandLine.addTextOption(
        "--endpoint",
        "ENDPOINT",
        "command ROUTER of the players, an empty text is tcp://127.0.0.1:5581 for node 1",
        "");
    commandLine.addTextOption(
        "--snapshot-endpoint",
        "ENDPOINT",
        "snapshot PUB of the room topics, an empty text is tcp://127.0.0.1:5592 for node 1",
        "");
    commandLine.addTextOption(
        "--spectator-endpoint",
        "ENDPOINT",
        "spectator XPUB of the delayed feeds, an empty text is tcp://127.0.0.1:5586 for node 1",
        "");
    commandLine.addTextOption("--advertise",
                              "ADDRESS",
                              "address in the endpoints that the node reports to the lobby",
                              "127.0.0.1");
    commandLine.addTextOption(
        "--lobby",
        "ENDPOINT",
        "lobby that the node reports to, an empty text runs open rooms without a lobby",
        "");
    commandLine.addNumberOption("--seed",
                                "N",
                                "seed of the first room, the next rooms count up from it",
                                1,
                                0,
                                std::numeric_limits<uint32_t>::max());
    commandLine.addTextOption(
        "--ticket-key",
        "FILE",
        "file with the ticket key of the lobby, an empty text accepts joins without ticket",
        "");
    commandLine.addTextOption(
        "--keys",
        "DIRECTORY",
        "directory with the arena_room CURVE key pair, an empty text runs without CURVE",
        "");
    commandLine.addTextOption(
        "--record",
        "DIRECTORY",
        "directory of the replay files of the matches, an empty text records nothing",
        "");
    commandLine.addNumberOption("--room-size",
                                "N",
                                "players of one room",
                                ArenaSettings::MAXIMUM_PLAYERS_PER_ROOM,
                                1,
                                ArenaSettings::MAXIMUM_PLAYERS_PER_ROOM);
    commandLine.addNumberOption("--rooms",
                                "N",
                                "rooms of the node",
                                ArenaSettings::MAXIMUM_ROOM_COUNT,
                                1,
                                ArenaSettings::MAXIMUM_ROOM_COUNT);
    commandLine.addNumberOption("--seconds",
                                "N",
                                "run time in seconds, zero runs until a stop",
                                0,
                                0,
                                86400);
    ProgramRunner::addControlOption(commandLine, "tcp://127.0.0.1:5611");
    commandLine.addNote(
        "--control without a value on the command line adds N - 1 to its port as well");
    int exitCode = 0;
    if (!commandLine.parse(argc, argv, exitCode)) {
        return exitCode;
    }

    // NETCOM_STUB
    Utils::logWarning("netcom_arena_room is not implemented yet");
    return CommonSettings::FAILED_EXIT_CODE;
}
