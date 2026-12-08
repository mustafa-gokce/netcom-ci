#include <cstdint>
#include <limits>
#include <string>
#include <string_view>
#include <vector>

#include "../../../core/include/HostClock.h"
#include "../../../core/include/Utils.h"
#include "../../../transport/include/Context.h"
#include "../../common/include/CommandLine.h"
#include "../../common/include/CommonSettings.h"
#include "../include/LedgerSettings.h"

/*
 * Option type.
 */
enum class OptionType : uint8_t {
    UNKNOWN = 0,     // unknown option
    SIZE = 1,        // smoke for every push
    SEED = 2,        // seed of the accounts
    SHARDS = 3,      // shard counts of the cases such as 1
    WORKERS = 4,     // worker counts of the cases such as 1
    SYNCHRONOUS = 5, // synchronous modes of the cases such as full
    CLIENTS = 6,     // client threads
    TRANSFERS = 7,   // transfers of a case
    DIRECTORY = 8,   // scratch directory of the databases
};

/*
 * Option type to string.
 */
std::string_view fromOptionType(OptionType optionType);

/*
 * String to option type.
 */
OptionType toOptionType(std::string_view optionType);

/*
 * Add the options of netcom_ledger_load to the option table.
 */
void addOptions(netcom::CommandLine::CommandLine &commandLine);

/*
 * Run the load cases of a size and print the invariant and measured lines, get the exit code.
 */
int run(const netcom::CommandLine::CommandLine &commandLine);

/*
 * Main entry point of the executable.
 */
int main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    using namespace netcom;

    // command line must be valid, the usage text and the version answer on the standard output
    const std::string versionText = std::string(APP_VERSION_STRING) + " (" + APP_GIT_HASH + ")";
    CommandLine::CommandLine commandLine("netcom_ledger_load", versionText);
    addOptions(commandLine);
    int exitCode = 0;
    if (!commandLine.parse(argc, argv, exitCode)) {
        return exitCode;
    }

    // run the program
    return run(commandLine);
}

std::string_view fromOptionType(const OptionType optionType)
{
    switch (optionType) {
    case OptionType::SIZE: {
        return {"--size"};
    }
    case OptionType::SEED: {
        return {"--seed"};
    }
    case OptionType::SHARDS: {
        return {"--shards"};
    }
    case OptionType::WORKERS: {
        return {"--workers"};
    }
    case OptionType::SYNCHRONOUS: {
        return {"--synchronous"};
    }
    case OptionType::CLIENTS: {
        return {"--clients"};
    }
    case OptionType::TRANSFERS: {
        return {"--transfers"};
    }
    case OptionType::DIRECTORY: {
        return {"--directory"};
    }
    case OptionType::UNKNOWN:
    default: {
        return {};
    }
    }
}

OptionType toOptionType(const std::string_view optionType)
{
    if (optionType == std::string_view("--size")) {
        return OptionType::SIZE;
    }
    if (optionType == std::string_view("--seed")) {
        return OptionType::SEED;
    }
    if (optionType == std::string_view("--shards")) {
        return OptionType::SHARDS;
    }
    if (optionType == std::string_view("--workers")) {
        return OptionType::WORKERS;
    }
    if (optionType == std::string_view("--synchronous")) {
        return OptionType::SYNCHRONOUS;
    }
    if (optionType == std::string_view("--clients")) {
        return OptionType::CLIENTS;
    }
    if (optionType == std::string_view("--transfers")) {
        return OptionType::TRANSFERS;
    }
    if (optionType == std::string_view("--directory")) {
        return OptionType::DIRECTORY;
    }
    return OptionType::UNKNOWN;
}

void addOptions(netcom::CommandLine::CommandLine &commandLine)
{
    using namespace netcom;

    // options of the program
    static constexpr uint64_t defaultSeed = 1;
    static constexpr uint64_t minimumSeed = 0;
    static constexpr uint64_t maximumSeed = std::numeric_limits<uint32_t>::max();
    static constexpr uint64_t defaultClients = 0;
    static constexpr uint64_t minimumClients = 0;
    static constexpr uint64_t maximumClients = 256;
    static constexpr uint64_t defaultTransfers = 0;
    static constexpr uint64_t minimumTransfers = 0;
    static constexpr uint64_t maximumTransfers = 10000000;
    commandLine.addTextOption(fromOptionType(OptionType::SIZE),
                              "SIZE",
                              "smoke for every push, full and soak for the nightly runs",
                              "smoke",
                              std::vector<std::string>({"smoke", "full", "soak"}));
    commandLine.addNumberOption(fromOptionType(OptionType::SEED),
                                "N",
                                "seed of the accounts, amounts and kills of the run",
                                defaultSeed,
                                minimumSeed,
                                maximumSeed);
    commandLine.addTextOption(fromOptionType(OptionType::SHARDS),
                              "LIST",
                              "shard counts of the cases such as 1,2, the size preset without it",
                              std::string());
    commandLine
        .addTextOption(fromOptionType(OptionType::WORKERS),
                       "LIST",
                       "worker counts of the cases such as 1,2,4,8, the size preset without it",
                       std::string());
    commandLine.addTextOption(
        fromOptionType(OptionType::SYNCHRONOUS),
        "LIST",
        "synchronous modes of the cases such as full,normal, the size preset without it",
        std::string());
    commandLine.addNumberOption(fromOptionType(OptionType::CLIENTS),
                                "N",
                                "client threads, the size preset for 0",
                                defaultClients,
                                minimumClients,
                                maximumClients);
    commandLine.addNumberOption(fromOptionType(OptionType::TRANSFERS),
                                "N",
                                "transfers of a case, the size preset for 0",
                                defaultTransfers,
                                minimumTransfers,
                                maximumTransfers);
    commandLine.addTextOption(fromOptionType(OptionType::DIRECTORY),
                              "DIR",
                              "scratch directory of the databases, emptied at the end",
                              "build/ledger-load");

    // notes of the usage text
    commandLine.addNote("Every case runs its servers in this process on tcp://127.0.0.1:* and "
                        "prints lines for tools/load_report.py.");
}

int run([[maybe_unused]] const netcom::CommandLine::CommandLine &commandLine)
{
    // NETCOM_STUB
    return netcom::CommonSettings::FAILED_EXIT_CODE;
}
