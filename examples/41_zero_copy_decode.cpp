#include <cstdint>

#include "../apps/common/include/CommandLine.h"
#include "../core/include/Settings.h"

/*
 * Main entry point of the executable.
 */
int main(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    using namespace netcom;

    // the command line answers --help and a wrong command line by itself
    static constexpr uint64_t defaultChunkCount = 16;
    static constexpr uint64_t maximumChunkCount = 100000;
    static constexpr uint64_t defaultChunkSize = 4096;
    static constexpr uint64_t defaultCredit = 8;
    static constexpr uint64_t maximumCredit = 1024;
    CommandLine::CommandLine commandLine("netcom_example_41_zero_copy_decode", "");
    commandLine.addNumberOption("--chunks",
                                "N",
                                "chunks of the large result",
                                defaultChunkCount,
                                1,
                                maximumChunkCount);
    commandLine.addNumberOption("--chunk-size",
                                "BYTES",
                                "bytes of one chunk, at most the maximum message size",
                                defaultChunkSize,
                                1,
                                Settings::MaximumMessageSize);
    commandLine.addNumberOption("--credit",
                                "N",
                                "chunks that the receiver grants at first",
                                defaultCredit,
                                1,
                                maximumCredit);
    commandLine.addFlag("--hwm-only",
                        "send every chunk at once and let the high-water mark hold them");
    commandLine.addNote(
        "It decodes every chunk by reference from its message and checks the CRC32.");
    int commandLineExitCode = 0;
    if (!commandLine.parse(argc, argv, commandLineExitCode)) {
        return commandLineExitCode;
    }

    // NETCOM_STUB
    return 0;
}
