#!/bin/bash

#
# arena_load_test.sh
#
# Load day of the arena with real processes on 127.0.0.1: a lobby, two room nodes and processes of bots.
#
# The script builds nothing, the build directory must hold netcom_arena_lobby, netcom_arena_room and netcom_arena_bots.
# It raises the soft limit of open files to the hard limit with ulimit -n, no root needed, and prints the limits used.
# The bots are split over --processes netcom_arena_bots processes, each with its --first-index, so the names differ.
# The lobby places them into --rooms rooms; with --relay PROFILE a quarter of the bots joins room node 1 directly
# through tools/hostile_relay.py with that profile.
# Halfway through the run room node 2 is killed: the lobby must re-place every player of it, the count of its
# "re-placed N players" lines must equal the players of node 2, and their match state is lost by design.
# At the end the control endpoints give the statistics: the tick p99 of every node must stay within --budget-ms, no
# bot may have given up except those of the killed node that the lobby could not re-place, and every invariant is
# printed as an "invariant,arena,NAME,ok|FAILED,DETAIL" line with the measured lines after it.
# The script is the load driver of tools/run_load_test.sh arena as well, which passes --size and --seed: smoke is the
# size of CI (32 bots, 4 rooms, 12 seconds), full the load day of L106 (1000 bots in 4 processes, 16 rooms, 60
# seconds) and soak 200 bots for 30 minutes with the resident memory of the room nodes sampled once a second and the
# invariant "memory flat"; an explicit option overrides the value of the size.
# The measured lines are "measured,arena,bots=B;rooms=R,tick_p50|tick_p99|bytes_per_second_per_player,VALUE,UNIT".
# Every case runs before the exit code is set, 0 means that every invariant held.
#
# usage: tests/e2e/arena_load_test.sh [build directory] [--size SIZE] [--bots N] [--rooms N] [--seconds N]
#        [--budget-ms N] [--seed N] [--processes N] [--relay PROFILE]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
readonly TIMEOUT_SECONDS="${TIMEOUT_SECONDS:-120}"
SIZE="smoke"
BOT_COUNT=""
ROOM_COUNT=""
SECONDS_OF_RUN=""
BUDGET_MSEC=8
SEED=1
PROCESS_COUNT=""
RELAY_PROFILE=""

# print the usage text
print_usage() {
    echo "usage: tests/e2e/arena_load_test.sh [build directory] [--size SIZE] [--bots N] [--rooms N] [--seconds N]"
    echo "       [--budget-ms N] [--seed N] [--processes N] [--relay PROFILE]"
    echo "  build directory  CMake build directory with the arena programs (default ${BUILD_DIRECTORY})"
    echo "  --size SIZE      smoke (32 bots, 4 rooms, 12 s), full (1000, 16, 60 s) or soak (200, 4, 1800 s) (default ${SIZE})"
    echo "  --bots N         bots of the run, at most 500 per process (default of the size)"
    echo "  --rooms N        rooms that the lobby fills with the bots (default of the size)"
    echo "  --seconds N      length of the run, room node 2 is killed halfway (default of the size)"
    echo "  --budget-ms N    tick budget, a tick p99 above it fails the run (default ${BUDGET_MSEC})"
    echo "  --seed N         seed of the rooms and the bots (default ${SEED})"
    echo "  --processes N    netcom_arena_bots processes that share the bots (default of the size)"
    echo "  --relay PROFILE  profile of tools/hostile_relay.py for a quarter of the bots, such as wan (default none)"
    echo "  TIMEOUT_SECONDS stops a program after that time (default ${TIMEOUT_SECONDS})"
}

# parse the arguments
BUILD_GIVEN="false"
while [[ $# -gt 0 ]]; do
    case "$1" in
        --help) print_usage; exit 0 ;;
        --size) SIZE="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
        --bots) BOT_COUNT="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
        --rooms) ROOM_COUNT="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
        --seconds) SECONDS_OF_RUN="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
        --budget-ms) BUDGET_MSEC="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
        --seed) SEED="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
        --processes) PROCESS_COUNT="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
        --relay) RELAY_PROFILE="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
        -*) echo "unknown option: $1" >&2; print_usage >&2; exit 64 ;;
        *)
            if [[ "${BUILD_GIVEN}" == "true" ]]; then
                echo "unexpected argument: $1" >&2
                print_usage >&2
                exit 64
            fi
            BUILD_DIRECTORY="$1"
            BUILD_GIVEN="true"
            shift
            ;;
    esac
done
case "${SIZE}" in
    smoke) BOT_COUNT="${BOT_COUNT:-32}"; ROOM_COUNT="${ROOM_COUNT:-4}"; SECONDS_OF_RUN="${SECONDS_OF_RUN:-12}"; PROCESS_COUNT="${PROCESS_COUNT:-2}" ;;
    full) BOT_COUNT="${BOT_COUNT:-1000}"; ROOM_COUNT="${ROOM_COUNT:-16}"; SECONDS_OF_RUN="${SECONDS_OF_RUN:-60}"; PROCESS_COUNT="${PROCESS_COUNT:-4}" ;;
    soak) BOT_COUNT="${BOT_COUNT:-200}"; ROOM_COUNT="${ROOM_COUNT:-4}"; SECONDS_OF_RUN="${SECONDS_OF_RUN:-1800}"; PROCESS_COUNT="${PROCESS_COUNT:-2}" ;;
    *) echo "unknown size: '${SIZE}', expected smoke, full or soak" >&2; print_usage >&2; exit 64 ;;
esac
for value in "${BOT_COUNT}" "${ROOM_COUNT}" "${SECONDS_OF_RUN}" "${BUDGET_MSEC}" "${SEED}" "${PROCESS_COUNT}"; do
    if [[ ! "${value}" =~ ^[0-9]+$ ]]; then
        echo "--bots, --rooms, --seconds, --budget-ms, --seed and --processes need a number, got: ${value}" >&2
        exit 64
    fi
done
readonly SIZE BOT_COUNT ROOM_COUNT SECONDS_OF_RUN BUDGET_MSEC SEED PROCESS_COUNT RELAY_PROFILE

# NETCOM_STUB
echo "arena_load_test.sh is not implemented yet" >&2
exit 1
