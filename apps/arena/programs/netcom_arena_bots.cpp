#include <cstdint>
#include <limits>
#include <string>
#include <vector>

#include "../../../core/include/HostClock.h"
#include "../../../core/include/Utils.h"
#include "../../../transport/include/Context.h"
#include "../../common/include/CommandLine.h"
#include "../../common/include/CommonSettings.h"
#include "../../common/include/ProgramRunner.h"
#include "../include/ArenaSettings.h"
#include "../include/BotClient.h"

/*
 * Main entry point of the executable.
 */
int main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    using namespace netcom;

    // command line must be valid, the usage text and the version answer on the standard output
    const std::string versionText = std::string(APP_VERSION_STRING) + " (" + APP_GIT_HASH + ")";
    CommandLine::CommandLine commandLine("netcom_arena_bots", versionText);
    commandLine.addTextOption("--room",
                              "ENDPOINT",
                              "command endpoint of a room node, the bots join it without a lobby",
                              "");
    commandLine.addTextOption("--lobby",
                              "ENDPOINT",
                              "lobby that places the bots, used when --room is not given",
                              "tcp://127.0.0.1:5580");
    commandLine.addNumberOption("--count",
                                "N",
                                "bots of this process",
                                ArenaSettings::DEFAULT_BOT_COUNT,
                                1,
                                ArenaSettings::MAXIMUM_BOTS_PER_PROCESS);
    commandLine.addNumberOption("--first-index",
                                "N",
                                "index of the first bot, the bots are named bot-<index>",
                                0,
                                0,
                                std::numeric_limits<uint32_t>::max());
    commandLine.addNumberOption("--seed",
                                "N",
                                "seed of the behaviours, bot i uses seed + i",
                                1,
                                0,
                                std::numeric_limits<uint32_t>::max());
    commandLine.addTextOption("--behaviour",
                              "BEHAVIOUR",
                              "behaviour of every bot",
                              "random",
                              std::vector<std::string>(
                                  {"random", "scripted", "idle", "speed-hack", "input-flood"}));
    commandLine.addTextOption("--script", "FILE", "script of the scripted behaviour", "");
    commandLine.addTextOption(
        "--keys",
        "DIRECTORY",
        "directory with the public keys arena_lobby and arena_room, an empty text uses no CURVE",
        "");
    commandLine.addNumberOption("--seconds",
                                "N",
                                "run time in seconds, zero runs until a stop",
                                0,
                                0,
                                86400);
    ProgramRunner::addControlOption(commandLine, "");
    commandLine.addNote(
        "the last line is the summary: bots, playing, gave up, kicked and refused counts");
    int exitCode = 0;
    if (!commandLine.parse(argc, argv, exitCode)) {
        return exitCode;
    }

    // NETCOM_STUB
    Utils::logWarning("netcom_arena_bots is not implemented yet");
    return CommonSettings::FAILED_EXIT_CODE;
}
