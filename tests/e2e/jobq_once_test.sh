#!/bin/bash

#
# jobq_once_test.sh
#
# Chaos test of the job broker with real processes on 127.0.0.1: every job is done once or dead-lettered with a report.
#
# The script builds nothing, the build directory must hold the four netcom_jobq programs.
# It runs a broker pair with journals, workers and a client, and while the client submits it kills workers at
# random, restarts the broker, fails the pair over and, with --relay, puts tools/hostile_relay.py with the profile
# between the client and the brokers. It samples the resident memory of every process once a second.
# It prints the invariant lines "invariant,jobq,done once,...", "invariant,jobq,none lost,..." and
# "invariant,jobq,memory flat,..." in the words of the .ps1 twin; the exit code is 1 when one failed.
# Until lecture L082 writes it, the script checks its command line and prints a skipped line (NETCOM_STUB).
#
# usage: tests/e2e/jobq_once_test.sh [build directory] [--jobs N] [--kill-workers N] [--failover N] [--relay PROFILE] [--seed N] [--restart-broker]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
JOB_COUNT="200"
KILL_WORKER_COUNT="2"
FAILOVER_COUNT="0"
RELAY_PROFILE=""
SEED="1"
RESTART_BROKER="false"

# print the usage text
print_usage() {
    echo "usage: tests/e2e/jobq_once_test.sh [build directory] [--jobs N] [--kill-workers N] [--failover N] [--relay PROFILE] [--seed N] [--restart-broker]"
    echo "  build directory  CMake build directory with the jobq programs (default ${BUILD_DIRECTORY})"
    echo "  --jobs N         jobs that the client submits (default 200)"
    echo "  --kill-workers N workers killed at random during the run (default 2)"
    echo "  --failover N     failovers of the broker pair during the run (default 0)"
    echo "  --relay PROFILE  profile of tools/hostile_relay.py between client and brokers, none by default"
    echo "  --seed N         seed of the client, the kills and the relay (default 1)"
    echo "  --restart-broker kill and restart the active broker once during the run"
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
        --kill-workers)
            if [[ $# -lt 2 ]]; then
                echo "--kill-workers needs a value" >&2
                print_usage >&2
                exit 64
            fi
            KILL_WORKER_COUNT="$2"
            shift 2
            ;;
        --failover)
            if [[ $# -lt 2 ]]; then
                echo "--failover needs a value" >&2
                print_usage >&2
                exit 64
            fi
            FAILOVER_COUNT="$2"
            shift 2
            ;;
        --relay)
            if [[ $# -lt 2 ]]; then
                echo "--relay needs a value" >&2
                print_usage >&2
                exit 64
            fi
            RELAY_PROFILE="$2"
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
        --restart-broker) RESTART_BROKER="true"; shift ;;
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
if [[ ! "${KILL_WORKER_COUNT}" =~ ^[0-9]+$ ]]; then
    echo "--kill-workers needs a number, got: ${KILL_WORKER_COUNT}" >&2
    exit 64
fi
if [[ ! "${FAILOVER_COUNT}" =~ ^[0-9]+$ ]]; then
    echo "--failover needs a number, got: ${FAILOVER_COUNT}" >&2
    exit 64
fi
case "${RELAY_PROFILE}" in
    "" | clean | lan | wan | slow | flaky | blackhole | partition | stall | corrupt) ;;
    *) echo "--relay must be one of clean, lan, wan, slow, flaky, blackhole, partition, stall, corrupt, got: ${RELAY_PROFILE}" >&2; exit 64 ;;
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

# NETCOM_STUB: the run is written with lecture L082
echo "skipped  jobq_once jobs=${JOB_COUNT} kill-workers=${KILL_WORKER_COUNT} failover=${FAILOVER_COUNT} relay=${RELAY_PROFILE} seed=${SEED} restart-broker=${RESTART_BROKER} in ${BUILD_DIRECTORY} (NETCOM_STUB: not written yet)"
exit 0
