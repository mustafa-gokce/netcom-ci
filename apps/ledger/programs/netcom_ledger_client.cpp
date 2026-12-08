#include <cstddef>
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
    UNKNOWN = 0,       // unknown option
    SERVER = 1,        // endpoints of the shards as ENDPOINT
    SHARDS = 2,        // number of shards of the ledger
    CLEARING = 3,      // endpoint of the clearing service of cross-shard transfers
    KEYS = 4,          // directory of the key files
    NAME = 5,          // name of the key pair of the client
    SERVER_KEY = 6,    // name of the public key of the servers
    INSECURE = 7,      // lab mode without CURVE
    SESSION = 8,       // file of the session token
    PASSWORD_FILE = 9, // file with the password of login
    CURRENCY = 10,     // currency of the amounts
    REQUEST_KEY = 11,  // 32 hexadecimal digits of the request key of a retry by hand
    SEED = 12,         // seed of the retry jitter and the worker selection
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
 * Add the options of netcom_ledger_client to the option table.
 */
void addOptions(netcom::CommandLine::CommandLine &commandLine);

/*
 * Run the command of a parsed command line, or the line mode of the shell command, and get the exit code.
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
    CommandLine::CommandLine commandLine("netcom_ledger_client", versionText);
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
    case OptionType::SERVER: {
        return {"--server"};
    }
    case OptionType::SHARDS: {
        return {"--shards"};
    }
    case OptionType::CLEARING: {
        return {"--clearing"};
    }
    case OptionType::KEYS: {
        return {"--keys"};
    }
    case OptionType::NAME: {
        return {"--name"};
    }
    case OptionType::SERVER_KEY: {
        return {"--server-key"};
    }
    case OptionType::INSECURE: {
        return {"--insecure"};
    }
    case OptionType::SESSION: {
        return {"--session"};
    }
    case OptionType::PASSWORD_FILE: {
        return {"--password-file"};
    }
    case OptionType::CURRENCY: {
        return {"--currency"};
    }
    case OptionType::REQUEST_KEY: {
        return {"--request-key"};
    }
    case OptionType::SEED: {
        return {"--seed"};
    }
    case OptionType::UNKNOWN:
    default: {
        return {};
    }
    }
}

OptionType toOptionType(const std::string_view optionType)
{
    if (optionType == std::string_view("--server")) {
        return OptionType::SERVER;
    }
    if (optionType == std::string_view("--shards")) {
        return OptionType::SHARDS;
    }
    if (optionType == std::string_view("--clearing")) {
        return OptionType::CLEARING;
    }
    if (optionType == std::string_view("--keys")) {
        return OptionType::KEYS;
    }
    if (optionType == std::string_view("--name")) {
        return OptionType::NAME;
    }
    if (optionType == std::string_view("--server-key")) {
        return OptionType::SERVER_KEY;
    }
    if (optionType == std::string_view("--insecure")) {
        return OptionType::INSECURE;
    }
    if (optionType == std::string_view("--session")) {
        return OptionType::SESSION;
    }
    if (optionType == std::string_view("--password-file")) {
        return OptionType::PASSWORD_FILE;
    }
    if (optionType == std::string_view("--currency")) {
        return OptionType::CURRENCY;
    }
    if (optionType == std::string_view("--request-key")) {
        return OptionType::REQUEST_KEY;
    }
    if (optionType == std::string_view("--seed")) {
        return OptionType::SEED;
    }
    return OptionType::UNKNOWN;
}

void addOptions(netcom::CommandLine::CommandLine &commandLine)
{
    using namespace netcom;

    // the command comes first, its arguments follow
    static constexpr size_t minimumArgumentCount = 1;
    static constexpr size_t maximumArgumentCount = 4;
    commandLine.setArguments("COMMAND [ARGUMENT...]", minimumArgumentCount, maximumArgumentCount);

    // options of the program
    static constexpr uint64_t defaultShards = 1;
    static constexpr uint64_t minimumShards = 1;
    static constexpr uint64_t maximumShards = LedgerSettings::MAXIMUM_SHARD_COUNT;
    static constexpr uint64_t defaultSeed = 1;
    static constexpr uint64_t minimumSeed = 0;
    static constexpr uint64_t maximumSeed = std::numeric_limits<uint32_t>::max();
    commandLine.addTextOption(
        fromOptionType(OptionType::SERVER),
        "LIST",
        "endpoints of the shards as ENDPOINT,... or N=ENDPOINT,..., the port table without it",
        std::string());
    commandLine.addNumberOption(fromOptionType(OptionType::SHARDS),
                                "N",
                                "number of shards of the ledger",
                                defaultShards,
                                minimumShards,
                                maximumShards);
    commandLine.addTextOption(fromOptionType(OptionType::CLEARING),
                              "ENDPOINT",
                              "endpoint of the clearing service of cross-shard transfers",
                              "tcp://127.0.0.1:5575");
    commandLine.addTextOption(fromOptionType(OptionType::KEYS),
                              "DIR",
                              "directory of the key files, the allow-list and the session key",
                              LedgerSettings::DEFAULT_KEY_DIRECTORY);
    commandLine.addTextOption(fromOptionType(OptionType::NAME),
                              "NAME",
                              "name of the key pair of the client",
                              "client");
    commandLine
        .addTextOption(fromOptionType(OptionType::SERVER_KEY),
                       "NAME",
                       "name of the public key of the servers, server-next during a rotation",
                       LedgerSettings::SERVER_KEY_NAME);
    commandLine.addFlag(fromOptionType(OptionType::INSECURE),
                        "lab mode without CURVE, ZAP and sessions, never for real money");
    commandLine.addTextOption(fromOptionType(OptionType::SESSION),
                              "FILE",
                              "file of the session token, KEYS/NAME.session without it",
                              std::string());
    commandLine.addTextOption(fromOptionType(OptionType::PASSWORD_FILE),
                              "FILE",
                              "file with the password of login, the standard input without it",
                              std::string());
    commandLine.addTextOption(fromOptionType(OptionType::CURRENCY),
                              "CODE",
                              "currency of the amounts, which are whole minor units such as cents",
                              LedgerSettings::DEFAULT_CURRENCY_CODE);
    commandLine.addTextOption(
        fromOptionType(OptionType::REQUEST_KEY),
        "HEX",
        "32 hexadecimal digits of the request key of a retry by hand, random without it",
        std::string());
    commandLine.addNumberOption(fromOptionType(OptionType::SEED),
                                "N",
                                "seed of the retry jitter and the worker selection",
                                defaultSeed,
                                minimumSeed,
                                maximumSeed);

    // notes of the usage text
    commandLine.addNote("commands:");
    commandLine.addNote(
        "  login USER                    log in and keep the session token in the session file");
    commandLine.addNote(
        "  open NAME [AMOUNT]            open an account with an opening deposit, 0 by default");
    commandLine.addNote("  deposit NAME AMOUNT           pay money into an account");
    commandLine.addNote("  withdraw NAME AMOUNT          pay money out of an account");
    commandLine.addNote(
        "  transfer FROM TO AMOUNT       move money, through the clearing service between shards");
    commandLine.addNote("  balance NAME                  print the balance and the held amount");
    commandLine.addNote(
        "  statement NAME [AFTER]        print the entries after an entry id, 0 by default");
    commandLine.addNote("  send-bytes SHARD TYPE HEX     send a body of any message type as it is, "
                        "for the hostile tests");
    commandLine.addNote(
        "  shell                         read commands line by line from the standard input");
    commandLine.addNote("A request without an answer prints OUTCOME_UNKNOWN with its retry report "
                        "and its request key.");
}

int run([[maybe_unused]] const netcom::CommandLine::CommandLine &commandLine)
{
    // NETCOM_STUB
    return netcom::CommonSettings::FAILED_EXIT_CODE;
}
