#!/bin/bash

#
# jobq_restart_test.sh
#
# Restart test of the job broker with real processes on 127.0.0.1: a hard kill loses no accepted job.
#
# The script builds nothing, the build directory must hold netcom_jobq_broker, netcom_jobq_worker and netcom_jobq_client.
# It starts a broker with a journal in a work directory, two burn workers and a client that submits the jobs,
# kills the broker with SIGKILL (Stop-Process on Windows) while jobs are queued and starts it again on the same journal.
# The broker prints "recovered N jobs", and the client must end with every job done exactly once.
# It prints the invariant lines "invariant,jobq,restart lost none,ok|FAILED,DETAIL" and
# "invariant,jobq,restart done once,ok|FAILED,DETAIL"; the exit code is 1 when one failed.
# Until lecture L077 writes it, the script checks its command line and prints a skipped line (NETCOM_STUB).
#
# usage: tests/e2e/jobq_restart_test.sh [build directory] [--jobs N] [--flush MODE] [--seed N]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
JOB_COUNT="100"
FLUSH_MODE="record"
SEED="1"

# print the usage text
print_usage() {
    echo "usage: tests/e2e/jobq_restart_test.sh [build directory] [--jobs N] [--flush MODE] [--seed N]"
    echo "  build directory  CMake build directory with the jobq programs (default ${BUILD_DIRECTORY})"
    echo "  --jobs N         jobs that the client submits (default 100)"
    echo "  --flush MODE     journal flush of the broker, record or batch (default record)"
    echo "  --seed N         seed of the client and the kill time (default 1)"
}

# parse the arguments
while [[ $# -gt 0 ]]; do
    case "$1" in
        --jobs)
            if [[ $# -lt 2 ]]; then
                echo "--jobs needs a value" >&2
                print_usage >&2
                exit 64
            fi
            JOB_COUNT="$2"
            shift 2
            ;;
        --flush)
            if [[ $# -lt 2 ]]; then
                echo "--flush needs a value" >&2
                print_usage >&2
                exit 64
            fi
            FLUSH_MODE="$2"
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
        --help) print_usage; exit 0 ;;
        -*) echo "unknown option: $1" >&2; print_usage >&2; exit 64 ;;
        *)
            BUILD_DIRECTORY="$1"
            shift
            ;;
    esac
done

# the values must be valid
if [[ ! "${JOB_COUNT}" =~ ^[0-9]+$ ]]; then
    echo "--jobs needs a number, got: ${JOB_COUNT}" >&2
    exit 64
fi
case "${FLUSH_MODE}" in
    record | batch) ;;
    *) echo "--flush must be one of record, batch, got: ${FLUSH_MODE}" >&2; exit 64 ;;
esac
if [[ ! "${SEED}" =~ ^[0-9]+$ ]]; then
    echo "--seed needs a number, got: ${SEED}" >&2
    exit 64
fi
if [[ ! -d "${BUILD_DIRECTORY}" ]]; then
    echo "${BUILD_DIRECTORY} is not a directory" >&2
    exit 66
fi
BUILD_DIRECTORY="$(cd "${BUILD_DIRECTORY}" && pwd)"
readonly BUILD_DIRECTORY

# NETCOM_STUB: the run is written with lecture L077
echo "skipped  jobq_restart jobs=${JOB_COUNT} flush=${FLUSH_MODE} seed=${SEED} in ${BUILD_DIRECTORY} (NETCOM_STUB: not written yet)"
exit 0
