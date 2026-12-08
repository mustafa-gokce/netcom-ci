#!/bin/bash

#
# jobq_load_test.sh
#
# Load driver of the job broker for tools/run_load_test.sh, with real processes on 127.0.0.1.
#
# The script builds nothing, the build directory must hold the four netcom_jobq programs.
# It runs a broker, workers and clients at the size and prints the lines that tools/load_report.py reads:
# "measured,jobq,strategy=S;workers=W;skew=K,throughput|wait_p50|wait_p99,VALUE,UNIT" per case, the invariant
# "invariant,jobq,jobs done,ok|FAILED,DETAIL", and with --large-result the resident memory of the client and the worker,
# sampled once a second by the script from /proc/<pid>/status ("measured,jobq,process=client,rss_peak,VALUE,KiB").
# The soak size also prints "invariant,jobq,memory flat,ok|FAILED,DETAIL" from those samples.
# tools/run_load_test.sh jobq runs this script in place of a load program and passes its options on.
# Until lecture L078 writes it, the script checks its command line and prints a skipped line (NETCOM_STUB).
#
# usage: tests/e2e/jobq_load_test.sh [build directory] [--size SIZE] [--seed N] [--strategy STRATEGY] [--workers LIST] [--skew N] [--large-result SIZE]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
SIZE="smoke"
SEED="1"
STRATEGY="LEAST_RECENTLY_USED"
WORKER_COUNTS="4"
SKEW="1"
LARGE_RESULT=""

# print the usage text
print_usage() {
    echo "usage: tests/e2e/jobq_load_test.sh [build directory] [--size SIZE] [--seed N] [--strategy STRATEGY] [--workers LIST] [--skew N] [--large-result SIZE]"
    echo "  build directory  CMake build directory with the jobq programs (default ${BUILD_DIRECTORY})"
    echo "  --size SIZE      size of the run: smoke, full or soak (default smoke)"
    echo "  --seed N         seed of the clients and the selection (default 1)"
    echo "  --strategy STRATEGYworker selection, or all for every strategy (default LEAST_RECENTLY_USED)"
    echo "  --workers LIST   worker counts, comma-separated (default 4)"
    echo "  --skew N         busy time of a slow job as a multiple of a normal one (default 1)"
    echo "  --large-result SIZEsize of a render result with K, M or G, none by default"
}

# parse the arguments
while [[ $# -gt 0 ]]; do
    case "$1" in
        --size)
            if [[ $# -lt 2 ]]; then
                echo "--size needs a value" >&2
                print_usage >&2
                exit 64
            fi
            SIZE="$2"
            shift 2
            ;;
        --seed)
            if [[ $# -lt 2 ]]; then
                echo "--seed needs a value" >&2
                print_usage >&2
                exit 64
            fi
            SEED="$2"
            shift 2
            ;;
        --strategy)
            if [[ $# -lt 2 ]]; then
                echo "--strategy needs a value" >&2
                print_usage >&2
                exit 64
            fi
            STRATEGY="$2"
            shift 2
            ;;
        --workers)
            if [[ $# -lt 2 ]]; then
                echo "--workers needs a value" >&2
                print_usage >&2
                exit 64
            fi
            WORKER_COUNTS="$2"
            shift 2
            ;;
        --skew)
            if [[ $# -lt 2 ]]; then
                echo "--skew needs a value" >&2
                print_usage >&2
                exit 64
            fi
            SKEW="$2"
            shift 2
            ;;
        --large-result)
            if [[ $# -lt 2 ]]; then
                echo "--large-result needs a value" >&2
                print_usage >&2
                exit 64
            fi
            LARGE_RESULT="$2"
            shift 2
            ;;
        --help) print_usage; exit 0 ;;
        -*) echo "unknown option: $1" >&2; print_usage >&2; exit 64 ;;
        *)
            BUILD_DIRECTORY="$1"
            shift
            ;;
    esac
done

# the values must be valid
case "${SIZE}" in
    smoke | full | soak) ;;
    *) echo "--size must be one of smoke, full, soak, got: ${SIZE}" >&2; exit 64 ;;
esac
if [[ ! "${SEED}" =~ ^[0-9]+$ ]]; then
    echo "--seed needs a number, got: ${SEED}" >&2
    exit 64
fi
case "${STRATEGY}" in
    ROUND_ROBIN | LEAST_RECENTLY_USED | LEAST_LOADED | POWER_OF_TWO_CHOICES | STICKY_KEY | all) ;;
    *) echo "--strategy must be one of ROUND_ROBIN, LEAST_RECENTLY_USED, LEAST_LOADED, POWER_OF_TWO_CHOICES, STICKY_KEY, all, got: ${STRATEGY}" >&2; exit 64 ;;
esac
if [[ ! "${WORKER_COUNTS}" =~ ^[0-9]+(,[0-9]+)*$ ]]; then
    echo "--workers needs numbers separated by commas, got: ${WORKER_COUNTS}" >&2
    exit 64
fi
if [[ ! "${SKEW}" =~ ^[0-9]+$ ]]; then
    echo "--skew needs a number, got: ${SKEW}" >&2
    exit 64
fi
if [[ -n "${LARGE_RESULT}" && ! "${LARGE_RESULT}" =~ ^[0-9]+[KMG]?$ ]]; then
    echo "--large-result needs a size such as 200M, got: ${LARGE_RESULT}" >&2
    exit 64
fi
if [[ ! -d "${BUILD_DIRECTORY}" ]]; then
    echo "${BUILD_DIRECTORY} is not a directory" >&2
    exit 66
fi
BUILD_DIRECTORY="$(cd "${BUILD_DIRECTORY}" && pwd)"
readonly BUILD_DIRECTORY

# NETCOM_STUB: the run is written with lecture L078
echo "skipped  jobq_load size=${SIZE} seed=${SEED} strategy=${STRATEGY} workers=${WORKER_COUNTS} skew=${SKEW} large-result=${LARGE_RESULT} in ${BUILD_DIRECTORY} (NETCOM_STUB: not written yet)"
exit 0
