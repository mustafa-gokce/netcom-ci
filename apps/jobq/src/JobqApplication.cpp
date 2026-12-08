#include "../include/JobqApplication.h"

#include "../../../core/include/Endpoint.h"
#include "../../../core/include/Settings.h"
#include "../../common/include/ProgramRunner.h"
#include "../include/JobqSettings.h"

namespace netcom::JobqApplication {

std::string_view fromClientCommandType(const ClientCommandType clientCommandType)
{
    switch (clientCommandType) {
    case ClientCommandType::SUBMIT: {
        return {"submit"};
    }
    case ClientCommandType::SUBMIT_BATCH: {
        return {"submit-batch"};
    }
    case ClientCommandType::DISCOVER: {
        return {"discover"};
    }
    case ClientCommandType::DEAD_LETTERS: {
        return {"dead-letters"};
    }
    case ClientCommandType::UNKNOWN:
    default: {
        return {};
    }
    }
}

ClientCommandType toClientCommandType(const std::string_view clientCommandType)
{
    if (clientCommandType == std::string_view("submit")) {
        return ClientCommandType::SUBMIT;
    }
    if (clientCommandType == std::string_view("submit-batch")) {
        return ClientCommandType::SUBMIT_BATCH;
    }
    if (clientCommandType == std::string_view("discover")) {
        return ClientCommandType::DISCOVER;
    }
    if (clientCommandType == std::string_view("dead-letters")) {
        return ClientCommandType::DEAD_LETTERS;
    }
    return ClientCommandType::UNKNOWN;
}

std::string_view fromOptionType(const OptionType optionType)
{
    switch (optionType) {
    case OptionType::NAME: {
        return {"--name"};
    }
    case OptionType::PRIMARY: {
        return {"--primary"};
    }
    case OptionType::BACKUP: {
        return {"--backup"};
    }
    case OptionType::CLIENTS: {
        return {"--clients"};
    }
    case OptionType::WORKERS: {
        return {"--workers"};
    }
    case OptionType::STATISTICS: {
        return {"--statistics"};
    }
    case OptionType::STATE: {
        return {"--state"};
    }
    case OptionType::PEER: {
        return {"--peer"};
    }
    case OptionType::JOURNAL: {
        return {"--journal"};
    }
    case OptionType::FLUSH: {
        return {"--flush"};
    }
    case OptionType::STRATEGY: {
        return {"--strategy"};
    }
    case OptionType::KEYS: {
        return {"--keys"};
    }
    case OptionType::TAP: {
        return {"--tap"};
    }
    case OptionType::SERVICE: {
        return {"--service"};
    }
    case OptionType::BROKERS: {
        return {"--brokers"};
    }
    case OptionType::CAPACITY: {
        return {"--capacity"};
    }
    case OptionType::MS: {
        return {"--ms"};
    }
    case OptionType::CRASH_ON: {
        return {"--crash-on"};
    }
    case OptionType::RESULT_SIZE: {
        return {"--result-size"};
    }
    case OptionType::PRIORITY: {
        return {"--priority"};
    }
    case OptionType::DEADLINE: {
        return {"--deadline"};
    }
    case OptionType::TRACE: {
        return {"--trace"};
    }
    case OptionType::TIMEOUT: {
        return {"--timeout"};
    }
    case OptionType::OUTPUT: {
        return {"--output"};
    }
    case OptionType::SEED: {
        return {"--seed"};
    }
    case OptionType::COUNT: {
        return {"--count"};
    }
    case OptionType::SECONDS: {
        return {"--seconds"};
    }
    case OptionType::UNKNOWN:
    default: {
        return {"--unknown"};
    }
    }
}

OptionType toOptionType(const std::string_view optionType)
{
    if (optionType == std::string_view("--name")) {
        return OptionType::NAME;
    }
    if (optionType == std::string_view("--primary")) {
        return OptionType::PRIMARY;
    }
    if (optionType == std::string_view("--backup")) {
        return OptionType::BACKUP;
    }
    if (optionType == std::string_view("--clients")) {
        return OptionType::CLIENTS;
    }
    if (optionType == std::string_view("--workers")) {
        return OptionType::WORKERS;
    }
    if (optionType == std::string_view("--statistics")) {
        return OptionType::STATISTICS;
    }
    if (optionType == std::string_view("--state")) {
        return OptionType::STATE;
    }
    if (optionType == std::string_view("--peer")) {
        return OptionType::PEER;
    }
    if (optionType == std::string_view("--journal")) {
        return OptionType::JOURNAL;
    }
    if (optionType == std::string_view("--flush")) {
        return OptionType::FLUSH;
    }
    if (optionType == std::string_view("--strategy")) {
        return OptionType::STRATEGY;
    }
    if (optionType == std::string_view("--keys")) {
        return OptionType::KEYS;
    }
    if (optionType == std::string_view("--tap")) {
        return OptionType::TAP;
    }
    if (optionType == std::string_view("--service")) {
        return OptionType::SERVICE;
    }
    if (optionType == std::string_view("--brokers")) {
        return OptionType::BROKERS;
    }
    if (optionType == std::string_view("--capacity")) {
        return OptionType::CAPACITY;
    }
    if (optionType == std::string_view("--ms")) {
        return OptionType::MS;
    }
    if (optionType == std::string_view("--crash-on")) {
        return OptionType::CRASH_ON;
    }
    if (optionType == std::string_view("--result-size")) {
        return OptionType::RESULT_SIZE;
    }
    if (optionType == std::string_view("--priority")) {
        return OptionType::PRIORITY;
    }
    if (optionType == std::string_view("--deadline")) {
        return OptionType::DEADLINE;
    }
    if (optionType == std::string_view("--trace")) {
        return OptionType::TRACE;
    }
    if (optionType == std::string_view("--timeout")) {
        return OptionType::TIMEOUT;
    }
    if (optionType == std::string_view("--output")) {
        return OptionType::OUTPUT;
    }
    if (optionType == std::string_view("--seed")) {
        return OptionType::SEED;
    }
    if (optionType == std::string_view("--count")) {
        return OptionType::COUNT;
    }
    if (optionType == std::string_view("--seconds")) {
        return OptionType::SECONDS;
    }
    return OptionType::UNKNOWN;
}

void addBrokerOptions(CommandLine::CommandLine &commandLine)
{
    // name and role in a pair
    commandLine.addTextOption(fromOptionType(OptionType::NAME),
                              "NAME",
                              "name of the broker in the logs, the statistics and the peer state",
                              "broker");
    commandLine.addFlag(fromOptionType(OptionType::PRIMARY),
                        "run as the primary of a Binary Star pair");
    commandLine
        .addFlag(fromOptionType(OptionType::BACKUP),
                 "run as the backup of a Binary Star pair, every default port moves up by 10");

    // endpoints, the defaults come from the port table
    const std::string clientEndpoint = Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS,
                                                                JobqSettings::BROKER_CLIENT_PORT);
    const std::string workerEndpoint = Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS,
                                                                JobqSettings::BROKER_WORKER_PORT);
    const std::string statisticsEndpoint
        = Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS, JobqSettings::BROKER_STATISTICS_PORT);
    const std::string stateEndpoint = Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS,
                                                               JobqSettings::BROKER_PEER_STATE_PORT);
    commandLine.addTextOption(fromOptionType(OptionType::CLIENTS),
                              "ENDPOINT",
                              "endpoint that the client ROUTER binds",
                              clientEndpoint);
    commandLine.addTextOption(fromOptionType(OptionType::WORKERS),
                              "ENDPOINT",
                              "endpoint that the worker ROUTER binds",
                              workerEndpoint);
    commandLine.addTextOption(fromOptionType(OptionType::STATISTICS),
                              "ENDPOINT",
                              "endpoint that the statistics PUB binds",
                              statisticsEndpoint);
    commandLine.addTextOption(fromOptionType(OptionType::STATE),
                              "ENDPOINT",
                              "endpoint that the peer state PUB of a pair binds",
                              stateEndpoint);
    commandLine
        .addTextOption(fromOptionType(OptionType::PEER),
                       "ENDPOINT",
                       "peer state endpoint of the other broker of a pair, by default its port",
                       "");

    // journal and selection
    commandLine
        .addTextOption(fromOptionType(OptionType::JOURNAL),
                       "FILE",
                       "journal of the accepted jobs that a restart replays, none by default",
                       "");
    commandLine.addTextOption(fromOptionType(OptionType::FLUSH),
                              "MODE",
                              "flush of the journal: record after every record, batch per batch",
                              "record",
                              std::vector<std::string>({"record", "batch"}));
    commandLine.addTextOption(fromOptionType(OptionType::STRATEGY),
                              "STRATEGY",
                              "worker selection of every service",
                              "LEAST_RECENTLY_USED",
                              std::vector<std::string>({"ROUND_ROBIN",
                                                        "LEAST_RECENTLY_USED",
                                                        "LEAST_LOADED",
                                                        "POWER_OF_TWO_CHOICES",
                                                        "STICKY_KEY"}));

    // security and operations
    commandLine.addTextOption(fromOptionType(OptionType::KEYS),
                              "DIR",
                              "key directory with broker.key and jobq-policy.txt, turns CURVE on",
                              "");
    commandLine.addTextOption(
        fromOptionType(OptionType::TAP),
        "ENDPOINT",
        "capture PUB of a steerable proxy tap in front of the clients, not with --keys",
        "");
    static constexpr uint64_t maximumSeed = 0xFFFFFFFF;
    commandLine.addNumberOption(fromOptionType(OptionType::SEED),
                                "N",
                                "seed of the worker selection",
                                1,
                                0,
                                maximumSeed);
    ProgramRunner::addControlOption(commandLine,
                                    Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS,
                                                             JobqSettings::BROKER_CONTROL_PORT));
}

void addWorkerOptions(CommandLine::CommandLine &commandLine)
{
    // service and name
    commandLine.addTextOption(fromOptionType(OptionType::SERVICE),
                              "SERVICE",
                              "service of the worker",
                              "checksum",
                              std::vector<std::string>({"checksum", "burn", "render", "echo"}));
    commandLine.addTextOption(fromOptionType(OptionType::NAME),
                              "NAME",
                              "name of the worker, a random one by default",
                              "");

    // brokers, the primary first
    const std::string brokerEndpoints
        = Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS, JobqSettings::BROKER_WORKER_PORT)
          + ","
          + Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS,
                                     static_cast<uint16_t>(JobqSettings::BROKER_WORKER_PORT
                                                           + JobqSettings::BACKUP_PORT_OFFSET));
    commandLine
        .addTextOption(fromOptionType(OptionType::BROKERS),
                       "LIST",
                       "worker endpoints of the brokers, comma-separated, the failover order",
                       brokerEndpoints);

    // work of the services
    static constexpr uint64_t maximumBurnPeriod = 3600000;
    commandLine.addNumberOption(fromOptionType(OptionType::CAPACITY),
                                "N",
                                "jobs that the worker runs at once, its credit",
                                JobqSettings::DEFAULT_WORKER_CREDIT,
                                1,
                                JobqSettings::MAXIMUM_WORKER_CREDIT);
    commandLine.addNumberOption(fromOptionType(OptionType::MS),
                                "MSEC",
                                "busy time of a burn job",
                                static_cast<uint64_t>(
                                    JobqSettings::DEFAULT_BURN_PERIOD_MSEC.count()),
                                0,
                                maximumBurnPeriod);
    commandLine
        .addNumberOption(fromOptionType(OptionType::CRASH_ON),
                         "N",
                         "crash at once on a job whose payload is the decimal text N, 0 for never",
                         0,
                         0,
                         JobqSettings::MAXIMUM_BATCH_COUNT);
    static constexpr uint64_t defaultResultSize = 1024 * 1024;
    commandLine.addNumberOption(fromOptionType(OptionType::RESULT_SIZE),
                                "BYTES",
                                "bytes of a render result, sent in chunks under credit",
                                defaultResultSize,
                                1,
                                JobqSettings::MAXIMUM_RESULT_SIZE);

    // security and the control endpoint
    commandLine
        .addTextOption(fromOptionType(OptionType::KEYS),
                       "DIR/NAME",
                       "key pair NAME of the directory DIR and DIR/broker.key, turns CURVE on",
                       "");
    static constexpr uint64_t maximumSeed = 0xFFFFFFFF;
    commandLine.addNumberOption(fromOptionType(OptionType::SEED),
                                "N",
                                "seed of the reconnect delays and the name, 0 for a random one",
                                0,
                                0,
                                maximumSeed);
    ProgramRunner::addControlOption(commandLine,
                                    Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS,
                                                             JobqSettings::WORKER_CONTROL_PORT));
}

void addClientOptions(CommandLine::CommandLine &commandLine)
{
    // the command comes first, its arguments follow
    static constexpr size_t minimumArgumentCount = 2;
    static constexpr size_t maximumArgumentCount = 3;
    commandLine.setArguments("COMMAND ARGUMENT...", minimumArgumentCount, maximumArgumentCount);

    // brokers, the primary first
    const std::string brokerEndpoints
        = Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS, JobqSettings::BROKER_CLIENT_PORT)
          + ","
          + Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS,
                                     static_cast<uint16_t>(JobqSettings::BROKER_CLIENT_PORT
                                                           + JobqSettings::BACKUP_PORT_OFFSET));
    commandLine
        .addTextOption(fromOptionType(OptionType::BROKERS),
                       "LIST",
                       "client endpoints of the brokers, comma-separated, the failover order",
                       brokerEndpoints);
    commandLine.addTextOption(fromOptionType(OptionType::NAME),
                              "NAME",
                              "name of the client, the start of its routing id",
                              "client");

    // header of the submitted jobs
    static constexpr uint64_t maximumDeadline = 86400000;
    static constexpr uint64_t maximumTraceId = 0xFFFFFFFFFFFFFFFF;
    commandLine.addTextOption(fromOptionType(OptionType::PRIORITY),
                              "PRIORITY",
                              "priority of the submitted jobs",
                              "normal",
                              std::vector<std::string>({"low", "normal", "high"}));
    commandLine.addNumberOption(fromOptionType(OptionType::DEADLINE),
                                "MSEC",
                                "time from the submission to the deadline of a job, 0 for none",
                                0,
                                0,
                                maximumDeadline);
    commandLine
        .addNumberOption(fromOptionType(OptionType::TRACE),
                         "ID",
                         "trace id of the submitted jobs that the monitor can follow, 0 for none",
                         0,
                         0,
                         maximumTraceId);
    commandLine.addNumberOption(fromOptionType(OptionType::TIMEOUT),
                                "MSEC",
                                "wait for a job without a deadline before the client gives it up",
                                static_cast<uint64_t>(
                                    JobqSettings::DEFAULT_JOB_TIMEOUT_MSEC.count()),
                                1,
                                maximumDeadline);
    commandLine.addTextOption(fromOptionType(OptionType::OUTPUT),
                              "FILE",
                              "file that submit writes the result to, printed as text by default",
                              "");

    // security and the seed
    commandLine
        .addTextOption(fromOptionType(OptionType::KEYS),
                       "DIR/NAME",
                       "key pair NAME of the directory DIR and DIR/broker.key, turns CURVE on",
                       "");
    static constexpr uint64_t maximumSeed = 0xFFFFFFFF;
    commandLine
        .addNumberOption(fromOptionType(OptionType::SEED),
                         "N",
                         "seed of the job ids, the routing id and the retries, 0 for a random one",
                         0,
                         0,
                         maximumSeed);

    // the commands
    commandLine.addNote("commands:");
    commandLine.addNote(
        "  submit SERVICE FILE           submit the content of FILE and print the result");
    commandLine.addNote(
        "  submit-batch SERVICE COUNT    submit the jobs 1 to COUNT, the payload is the number");
    commandLine.addNote("  discover SERVICE              ask whether the broker serves SERVICE");
    commandLine.addNote("  dead-letters SERVICE          list the dead letters of SERVICE");
}

void addMonitorOptions(CommandLine::CommandLine &commandLine)
{
    // what the monitor reads
    commandLine.addTextOption(fromOptionType(OptionType::STATISTICS),
                              "ENDPOINT",
                              "statistics endpoint of the broker",
                              Endpoint::getTcpEndpoint(Settings::LOOPBACK_ADDRESS,
                                                       JobqSettings::BROKER_STATISTICS_PORT));
    static constexpr uint64_t maximumTraceId = 0xFFFFFFFFFFFFFFFF;
    commandLine
        .addNumberOption(fromOptionType(OptionType::TRACE),
                         "ID",
                         "follow the jobs with this trace id instead of the statistics, 0 for none",
                         0,
                         0,
                         maximumTraceId);
    commandLine.addTextOption(fromOptionType(OptionType::TAP),
                              "ENDPOINT",
                              "print the messages of the capture PUB of a broker tap instead",
                              "");

    // when the monitor ends
    static constexpr uint64_t maximumCount = 1000000;
    static constexpr uint64_t maximumSeconds = 86400;
    commandLine
        .addNumberOption(fromOptionType(OptionType::COUNT),
                         "N",
                         "publications after which the monitor ends, 0 runs until it is stopped",
                         0,
                         0,
                         maximumCount);
    commandLine.addNumberOption(fromOptionType(OptionType::SECONDS),
                                "N",
                                "seconds after which the monitor ends, 0 runs until it is stopped",
                                0,
                                0,
                                maximumSeconds);

    // security
    commandLine
        .addTextOption(fromOptionType(OptionType::KEYS),
                       "DIR/NAME",
                       "key pair NAME of the directory DIR and DIR/broker.key, turns CURVE on",
                       "");
}

bool parseEndpointList([[maybe_unused]] const std::string &text,
                       [[maybe_unused]] std::vector<std::string> &endpoints)
{
    // NETCOM_STUB
    return false;
}

bool loadClientKeys([[maybe_unused]] const std::string &keyPath,
                    [[maybe_unused]] SocketOptions::SocketOptions &socketOptions,
                    [[maybe_unused]] std::string &errorText)
{
    // NETCOM_STUB
    return false;
}

JobqApplication::JobqApplication(Context::Context &context, const Clock::Clock &clock)
    : JobClientHandler::JobClientHandler()
    , SubscriberHandler::SubscriberHandler()
    , context(context)
    , clock(clock)
    , outputLines()
    , jobNumbers()
    , outputStream()
    , doneCount(0)
    , failedCount(0)
    , statisticsCount(0)
    , traceId(0)
{
    // NETCOM_STUB
}

JobqApplication::~JobqApplication()
{
    // NETCOM_STUB
}

int JobqApplication::runBroker([[maybe_unused]] const CommandLine::CommandLine &commandLine)
{
    // NETCOM_STUB
    return 0;
}

int JobqApplication::runWorker([[maybe_unused]] const CommandLine::CommandLine &commandLine)
{
    // NETCOM_STUB
    return 0;
}

int JobqApplication::runClient([[maybe_unused]] const CommandLine::CommandLine &commandLine)
{
    // NETCOM_STUB
    return 0;
}

int JobqApplication::runMonitor([[maybe_unused]] const CommandLine::CommandLine &commandLine)
{
    // NETCOM_STUB
    return 0;
}

void JobqApplication::onAcceptedJob([[maybe_unused]] const uint64_t jobId,
                                    [[maybe_unused]] const uint64_t queuedCount)
{
    // NETCOM_STUB
}

void JobqApplication::onReceivedChunk([[maybe_unused]] const uint64_t jobId,
                                      [[maybe_unused]] const uint32_t attempt,
                                      [[maybe_unused]] const uint64_t chunkIndex,
                                      [[maybe_unused]] const uint8_t *data,
                                      [[maybe_unused]] const size_t size)
{
    // NETCOM_STUB
}

void JobqApplication::onReceivedResult(
    [[maybe_unused]] const uint64_t jobId,
    [[maybe_unused]] const JobqMessages::ResultMessage &resultMessage)
{
    // NETCOM_STUB
}

void JobqApplication::onFailedJob(
    [[maybe_unused]] const uint64_t jobId,
    [[maybe_unused]] const JobqDefinitions::JobqStatusType jobqStatusType,
    [[maybe_unused]] const std::string_view reasonText)
{
    // NETCOM_STUB
}

void JobqApplication::onReceivedPublication([[maybe_unused]] const std::string &topic,
                                            [[maybe_unused]] const Envelope::Envelope &envelope)
{
    // NETCOM_STUB
}

void JobqApplication::onReceivedGap([[maybe_unused]] const std::string &topic,
                                    [[maybe_unused]] const uint64_t firstMissing,
                                    [[maybe_unused]] const uint64_t lastMissing)
{
    // NETCOM_STUB
}

const std::vector<std::string> &JobqApplication::getOutputLines() const
{
    // NETCOM_STUB
    return this->outputLines;
}

uint64_t JobqApplication::getDoneCount() const
{
    // NETCOM_STUB
    return 0;
}

uint64_t JobqApplication::getFailedCount() const
{
    // NETCOM_STUB
    return 0;
}

void JobqApplication::addOutputLine([[maybe_unused]] const std::string &line)
{
    // NETCOM_STUB
}

void JobqApplication::addStatisticsLines(
    [[maybe_unused]] const JobqMessages::StatisticsMessage &statisticsMessage)
{
    // NETCOM_STUB
}

} // namespace netcom::JobqApplication
