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
    CommandLine::CommandLine commandLine("netcom_fleet_cache", versionText);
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

    // the three services of the cache program
    commandLine.addTextOption(
        "--mode",
        "MODE",
        "lvc runs the last value cache, registry the device registry, mirror a replica",
        "lvc",
        {"lvc", "registry", "mirror"});

    // the last value cache
    commandLine.addTextOption("--upstream",
                              "ENDPOINT",
                              "public XPUB of the proxy that the cache subscribes to",
                              "tcp://127.0.0.1:" + std::to_string(FleetSettings::PROXY_PUBLIC_PORT));
    commandLine.addTextOption("--downstream",
                              "ENDPOINT",
                              "XPUB of the cache for the late subscribers",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::CACHE_LAST_VALUE_PORT));
    commandLine
        .addNumberOption("--max-topics",
                         "N",
                         "most cached topics, a new topic replaces the one updated longest ago",
                         FleetSettings::MAXIMUM_CACHED_TOPIC_COUNT,
                         1,
                         UINT32_MAX);
    commandLine
        .addNumberOption("--max-age",
                         "SECONDS",
                         "seconds without a value after which a topic is forgotten, 0 for never",
                         static_cast<uint64_t>(FleetSettings::CACHED_TOPIC_MAXIMUM_AGE_MSEC.count()
                                               / 1000),
                         0,
                         UINT32_MAX);

    // the registry and its mirror
    commandLine.addTextOption("--snapshot",
                              "ENDPOINT",
                              "ROUTER of the registry snapshots",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::CACHE_SNAPSHOT_PORT));
    commandLine.addTextOption("--updates",
                              "ENDPOINT",
                              "PUB of the registry updates",
                              "tcp://127.0.0.1:" + std::to_string(FleetSettings::CACHE_UPDATE_PORT));
    commandLine.addTextOption("--presence",
                              "ENDPOINT",
                              "PULL of the presence updates of the devices",
                              "tcp://127.0.0.1:"
                                  + std::to_string(FleetSettings::CACHE_PRESENCE_PORT));
    commandLine.addTextOption(
        "--prefix",
        "PREFIX",
        "device prefix of the replica of the mirror mode, empty for the whole registry",
        "");
    commandLine.addNumberOption("--seed", "N", "seed of the backoff of the mirror", 1, 0, UINT32_MAX);
    ProgramRunner::addControlOption(commandLine,
                                    "tcp://127.0.0.1:"
                                        + std::to_string(FleetSettings::CACHE_CONTROL_PORT));
}

int run([[maybe_unused]] const netcom::CommandLine::CommandLine &commandLine)
{
    using namespace netcom;

    // NETCOM_STUB
    Utils::printErrorLine("netcom_fleet_cache: not built yet (NETCOM_STUB)");
    return CommonSettings::FAILED_EXIT_CODE;
}
