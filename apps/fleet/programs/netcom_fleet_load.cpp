#include <cstdint>
#include <string>

#include "../../../core/include/HostClock.h"
#include "../../../core/include/Utils.h"
#include "../../../transport/include/Context.h"
#include "../../common/include/CommandLine.h"
#include "../../common/include/CommonSettings.h"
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
    CommandLine::CommandLine commandLine("netcom_fleet_load", versionText);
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

    // the size of the run
    commandLine.addTextOption("--size",
                              "SIZE",
                              "smoke for CI, full for the knee, soak for the memory band",
                              "smoke",
                              {"smoke", "full", "soak"});
    commandLine.addNumberOption("--seed", "N", "seed of the devices", 1, 0, UINT32_MAX);
    commandLine.addNote(
        "prints invariant,fleet,NAME,ok|FAILED,DETAIL and measured,fleet,NAME,VALUE,UNIT lines");
}

int run([[maybe_unused]] const netcom::CommandLine::CommandLine &commandLine)
{
    using namespace netcom;

    // NETCOM_STUB
    Utils::printLine("invariant,fleet,driver,FAILED,not built yet (NETCOM_STUB)");
    return CommonSettings::FAILED_EXIT_CODE;
}
