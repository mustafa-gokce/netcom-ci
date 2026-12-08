#!/bin/bash

#
# jobq_failover_test.sh
#
# Failover test of the Binary Star pair with real processes on 127.0.0.1: every queued job completes after the failover.
#
# The script builds nothing, the build directory must hold the four netcom_jobq programs.
# It starts a primary and a backup broker, workers that know both, and a client with both endpoints,
# stops the primary while jobs are queued and waits until the backup is ACTIVE and the client is done.
# It counts the jobs that were unfinished at the kill and the jobs completed after it and prints
# "jobs queued at the failover: N; completed after: N" and "invariant,jobq,failover completed,ok|FAILED,DETAIL".
# The exit code is 1 when the two counts differ or a job ended without a result.
# Until lecture L081 writes it, the script checks its command line and prints a skipped line (NETCOM_STUB).
#
# usage: tests/e2e/jobq_failover_test.sh [build directory] [--jobs N] [--seed N]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
JOB_COUNT="100"
SEED="1"

# print the usage text
print_usage() {
    echo "usage: tests/e2e/jobq_failover_test.sh [build directory] [--jobs N] [--seed N]"
    echo "  build directory  CMake build directory with the jobq programs (default ${BUILD_DIRECTORY})"
    echo "  --jobs N         jobs that the client submits (default 100)"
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

# NETCOM_STUB: the run is written with lecture L081
echo "skipped  jobq_failover jobs=${JOB_COUNT} seed=${SEED} in ${BUILD_DIRECTORY} (NETCOM_STUB: not written yet)"
exit 0
