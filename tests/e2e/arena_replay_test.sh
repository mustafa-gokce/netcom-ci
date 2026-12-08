#!/bin/bash

#
# arena_replay_test.sh
#
# End-to-end test of the arena replays with real processes on 127.0.0.1.
#
# The script builds nothing, the build directory must hold netcom_arena_room, netcom_arena_bots and netcom_arena_replay.
# The golden leg replays tests/test_data/arena/golden_match.replay and compares its final checksum with the one in
# tests/test_data/arena/golden_match.checksum, netcom_arena_replay prints "replay: equal to golden".
# The live leg runs a room node with --record and scripted bots for a few seconds, stops the node, replays the new file
# and requires every recorded keyframe checksum to be reached again (mismatches 0).
# A third leg replays a copy of the live file cut in the middle of a record: the torn tail is skipped and counted.
# Every program binds tcp://127.0.0.1:* and the script reads the bound endpoint from its "Started <Class> on
# <endpoint>" line, so no port is fixed. Every case runs before the exit code is set, 0 means that every case passed.
#
# usage: tests/e2e/arena_replay_test.sh [build directory] [--seconds N] [--seed N]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
readonly TIMEOUT_SECONDS="${TIMEOUT_SECONDS:-60}"
SECONDS_OF_MATCH=5
SEED=1

# print the usage text
print_usage() {
    echo "usage: tests/e2e/arena_replay_test.sh [build directory] [--seconds N] [--seed N]"
    echo "  build directory  CMake build directory with the arena programs (default ${BUILD_DIRECTORY})"
    echo "  --seconds N      length of the live match in seconds (default ${SECONDS_OF_MATCH})"
    echo "  --seed N         seed of the room and the bots of the live match (default ${SEED})"
    echo "  TIMEOUT_SECONDS stops a program after that time (default ${TIMEOUT_SECONDS})"
}

# parse the arguments
BUILD_GIVEN="false"
while [[ $# -gt 0 ]]; do
    case "$1" in
        --help) print_usage; exit 0 ;;
        --seconds) SECONDS_OF_MATCH="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
        --seed) SEED="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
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
for value in "${SECONDS_OF_MATCH}" "${SEED}"; do
    if [[ ! "${value}" =~ ^[0-9]+$ ]]; then
        echo "--seconds and --seed need a number, got: ${value}" >&2
        exit 64
    fi
done
readonly SECONDS_OF_MATCH
readonly SEED

# NETCOM_STUB
echo "arena_replay_test.sh is not implemented yet" >&2
exit 1
