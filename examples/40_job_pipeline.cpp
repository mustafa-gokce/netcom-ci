#include <cstdint>

#include "../apps/common/include/CommandLine.h"

/*
 * Main entry point of the executable.
 */
int main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    using namespace netcom;

    // the command line answers --help and a wrong command line by itself
    static constexpr uint64_t defaultWorkerCount = 4;
    static constexpr uint64_t maximumWorkerCount = 32;
    static constexpr uint64_t defaultJobCount = 100;
    static constexpr uint64_t maximumJobCount = 100000;
    static constexpr uint64_t defaultJobDuration = 5;
    static constexpr uint64_t maximumJobDuration = 1000;
    static constexpr uint64_t defaultHighWaterMark = 1000;
    static constexpr uint64_t maximumHighWaterMark = 100000;
    CommandLine::CommandLine commandLine("netcom_example_40_job_pipeline", "");
    commandLine.addNumberOption("--workers",
                                "N",
                                "worker threads that pull the jobs",
                                defaultWorkerCount,
                                1,
                                maximumWorkerCount);
    commandLine.addNumberOption("--jobs",
                                "N",
                                "jobs that the ventilator pushes",
                                defaultJobCount,
                                1,
                                maximumJobCount);
    commandLine.addNumberOption("--ms",
                                "MSEC",
                                "busy time of a normal job",
                                defaultJobDuration,
                                0,
                                maximumJobDuration);
    commandLine.addTextOption("--skew",
                              "FRACTION",
                              "share of the jobs, from 0 to 1, that take ten times the busy time",
                              "0");
    commandLine.addFlag("--slow-worker", "the first worker runs every job ten times slower");
    commandLine.addFlag("--streamer",
                        "the jobs pass a PULL to PUSH streamer on their way to the workers");
    commandLine.addNumberOption("--hwm",
                                "N",
                                "send high-water mark of the ventilator, where its PUSH blocks",
                                defaultHighWaterMark,
                                1,
                                maximumHighWaterMark);
    commandLine.addNote("It prints the makespan and the jobs of every worker.");
    int commandLineExitCode = 0;
    if (!commandLine.parse(argc, argv, commandLineExitCode)) {
        return commandLineExitCode;
    }

    // NETCOM_STUB
    return 0;
}
