#include "../include/LedgerAdmin.h"

#include <cstddef>

#include "../../common/include/CommonSettings.h"
#include "../include/LedgerSettings.h"

namespace netcom::LedgerAdmin {

std::string_view fromAdminCommandType(const AdminCommandType adminCommandType)
{
    switch (adminCommandType) {
    case AdminCommandType::KEYGEN: {
        return {"keygen"};
    }
    case AdminCommandType::ADD_CLIENT_KEY: {
        return {"add-client-key"};
    }
    case AdminCommandType::REVOKE: {
        return {"revoke"};
    }
    case AdminCommandType::ADD_USER: {
        return {"add-user"};
    }
    case AdminCommandType::VERIFY_AUDIT: {
        return {"verify-audit"};
    }
    case AdminCommandType::BACKUP: {
        return {"backup"};
    }
    case AdminCommandType::RESTORE: {
        return {"restore"};
    }
    case AdminCommandType::CHECK: {
        return {"check"};
    }
    case AdminCommandType::UNKNOWN:
    default: {
        return {};
    }
    }
}

AdminCommandType toAdminCommandType(const std::string_view adminCommandType)
{
    if (adminCommandType == std::string_view("keygen")) {
        return AdminCommandType::KEYGEN;
    }
    if (adminCommandType == std::string_view("add-client-key")) {
        return AdminCommandType::ADD_CLIENT_KEY;
    }
    if (adminCommandType == std::string_view("revoke")) {
        return AdminCommandType::REVOKE;
    }
    if (adminCommandType == std::string_view("add-user")) {
        return AdminCommandType::ADD_USER;
    }
    if (adminCommandType == std::string_view("verify-audit")) {
        return AdminCommandType::VERIFY_AUDIT;
    }
    if (adminCommandType == std::string_view("backup")) {
        return AdminCommandType::BACKUP;
    }
    if (adminCommandType == std::string_view("restore")) {
        return AdminCommandType::RESTORE;
    }
    if (adminCommandType == std::string_view("check")) {
        return AdminCommandType::CHECK;
    }
    return AdminCommandType::UNKNOWN;
}

std::string_view fromAdminOptionType(const AdminOptionType adminOptionType)
{
    switch (adminOptionType) {
    case AdminOptionType::DIRECTORY: {
        return {"--directory"};
    }
    case AdminOptionType::NAME: {
        return {"--name"};
    }
    case AdminOptionType::ROLE: {
        return {"--role"};
    }
    case AdminOptionType::DATABASE: {
        return {"--database"};
    }
    case AdminOptionType::PASSWORD_FILE: {
        return {"--password-file"};
    }
    case AdminOptionType::TO: {
        return {"--to"};
    }
    case AdminOptionType::FROM: {
        return {"--from"};
    }
    case AdminOptionType::REPLAY: {
        return {"--replay"};
    }
    case AdminOptionType::JOURNAL: {
        return {"--journal"};
    }
    case AdminOptionType::UNKNOWN:
    default: {
        return {};
    }
    }
}

AdminOptionType toAdminOptionType(const std::string_view adminOptionType)
{
    if (adminOptionType == std::string_view("--directory")) {
        return AdminOptionType::DIRECTORY;
    }
    if (adminOptionType == std::string_view("--name")) {
        return AdminOptionType::NAME;
    }
    if (adminOptionType == std::string_view("--role")) {
        return AdminOptionType::ROLE;
    }
    if (adminOptionType == std::string_view("--database")) {
        return AdminOptionType::DATABASE;
    }
    if (adminOptionType == std::string_view("--password-file")) {
        return AdminOptionType::PASSWORD_FILE;
    }
    if (adminOptionType == std::string_view("--to")) {
        return AdminOptionType::TO;
    }
    if (adminOptionType == std::string_view("--from")) {
        return AdminOptionType::FROM;
    }
    if (adminOptionType == std::string_view("--replay")) {
        return AdminOptionType::REPLAY;
    }
    if (adminOptionType == std::string_view("--journal")) {
        return AdminOptionType::JOURNAL;
    }
    return AdminOptionType::UNKNOWN;
}

void addOptions(CommandLine::CommandLine &commandLine)
{
    // the command comes first, its arguments follow
    static constexpr size_t minimumArgumentCount = 1;
    static constexpr size_t maximumArgumentCount = 3;
    commandLine.setArguments("COMMAND [ARGUMENT...]", minimumArgumentCount, maximumArgumentCount);

    // options of the key commands
    commandLine.addTextOption(fromAdminOptionType(AdminOptionType::DIRECTORY),
                              "DIR",
                              "key directory of keygen, add-client-key and revoke",
                              LedgerSettings::DEFAULT_KEY_DIRECTORY);
    commandLine
        .addTextOption(fromAdminOptionType(AdminOptionType::NAME),
                       "NAME",
                       "name of the key pair that keygen writes, NAME.key and NAME.key_secret",
                       LedgerSettings::SERVER_KEY_NAME);
    commandLine.addTextOption(fromAdminOptionType(AdminOptionType::ROLE),
                              "ROLE",
                              "role that add-client-key gives the key",
                              "client",
                              std::vector<std::string>({"client", "auditor", "clearing"}));

    // options of the database commands
    commandLine.addTextOption(fromAdminOptionType(AdminOptionType::DATABASE),
                              "FILE",
                              "database file, a comma list of the shard databases for check",
                              LedgerSettings::DEFAULT_DATABASE_PATH);
    commandLine.addTextOption(fromAdminOptionType(AdminOptionType::PASSWORD_FILE),
                              "FILE",
                              "file with the password of add-user, the standard input without it",
                              std::string());
    commandLine.addTextOption(fromAdminOptionType(AdminOptionType::TO),
                              "FILE",
                              "target file of backup and restore",
                              std::string());
    commandLine.addTextOption(fromAdminOptionType(AdminOptionType::FROM),
                              "FILE",
                              "backup file that restore copies",
                              std::string());
    commandLine.addTextOption(fromAdminOptionType(AdminOptionType::REPLAY),
                              "FILE",
                              "audit store whose records restore replays after the backup",
                              std::string());
    commandLine.addTextOption(fromAdminOptionType(AdminOptionType::JOURNAL),
                              "FILE",
                              "audit store of verify-audit, or the saga log of check",
                              std::string());

    // commands of the usage text
    commandLine.addNote("commands:");
    commandLine.addNote(
        "  keygen                        write a key pair, and the session key when it is missing");
    commandLine.addNote(
        "  add-client-key NAME FILE      allow the public key of FILE as NAME with --role");
    commandLine.addNote("  revoke NAME                   remove NAME from the allow-list");
    commandLine.addNote(
        "  add-user NAME                 store a user with the hash of its password");
    commandLine.addNote(
        "  verify-audit                  verify the audit chain of --database or --journal");
    commandLine.addNote(
        "  backup                        copy --database to --to while servers write");
    commandLine.addNote(
        "  restore                       copy --from to --to and replay --replay after it");
    commandLine.addNote(
        "  check                         print the invariant lines of --database and --journal");
}

LedgerAdmin::LedgerAdmin(const Clock::Clock &clock)
    : clock(clock)
    , outputLines()
{
    // NETCOM_STUB
}

LedgerAdmin::~LedgerAdmin() {}

int LedgerAdmin::run([[maybe_unused]] const CommandLine::CommandLine &commandLine)
{
    // NETCOM_STUB
    return CommonSettings::FAILED_EXIT_CODE;
}

int LedgerAdmin::runKeygen([[maybe_unused]] const std::string &keyDirectory,
                           [[maybe_unused]] const std::string &keyName)
{
    // NETCOM_STUB
    return CommonSettings::FAILED_EXIT_CODE;
}

int LedgerAdmin::runAddClientKey(
    [[maybe_unused]] const std::string &keyDirectory,
    [[maybe_unused]] const std::string &keyName,
    [[maybe_unused]] const std::string &publicKeyPath,
    [[maybe_unused]] const LedgerDefinitions::LedgerRoleType ledgerRoleType)
{
    // NETCOM_STUB
    return CommonSettings::FAILED_EXIT_CODE;
}

int LedgerAdmin::runRevoke([[maybe_unused]] const std::string &keyDirectory,
                           [[maybe_unused]] const std::string &keyName)
{
    // NETCOM_STUB
    return CommonSettings::FAILED_EXIT_CODE;
}

int LedgerAdmin::runAddUser([[maybe_unused]] const std::string &databasePath,
                            [[maybe_unused]] const std::string &userName,
                            [[maybe_unused]] const std::string &password)
{
    // NETCOM_STUB
    return CommonSettings::FAILED_EXIT_CODE;
}

int LedgerAdmin::runVerifyAudit([[maybe_unused]] const std::string &databasePath,
                                [[maybe_unused]] const std::string &journalPath)
{
    // NETCOM_STUB
    return CommonSettings::FAILED_EXIT_CODE;
}

int LedgerAdmin::runBackup([[maybe_unused]] const std::string &databasePath,
                           [[maybe_unused]] const std::string &targetPath)
{
    // NETCOM_STUB
    return CommonSettings::FAILED_EXIT_CODE;
}

int LedgerAdmin::runRestore([[maybe_unused]] const std::string &backupPath,
                            [[maybe_unused]] const std::string &targetPath,
                            [[maybe_unused]] const std::string &replayPath)
{
    // NETCOM_STUB
    return CommonSettings::FAILED_EXIT_CODE;
}

int LedgerAdmin::runCheck([[maybe_unused]] const std::vector<std::string> &databasePaths,
                          [[maybe_unused]] const std::string &journalPath)
{
    // NETCOM_STUB
    [[maybe_unused]] const Clock::Clock &stubClock = this->clock;
    return CommonSettings::FAILED_EXIT_CODE;
}

const std::vector<std::string> &LedgerAdmin::getOutputLines() const
{
    // expose the printed lines
    return this->outputLines;
}

void LedgerAdmin::printLine([[maybe_unused]] const std::string &line)
{
    // NETCOM_STUB
}

} // namespace netcom::LedgerAdmin
