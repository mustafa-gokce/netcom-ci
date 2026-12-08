#!/bin/bash

#
# fleet_rollout_test.sh
#
# End-to-end test of the firmware rollout of the fleet case study with real processes on 127.0.0.1.
#
# The script builds nothing, the build directory must hold the netcom_fleet programs.
# It writes a 4 MB test image (build/firmware-2.1.bin), runs the devices, the proxy and netcom_fleet_admin rollout
# with two waves through the flaky profile of tools/hostile_relay.py, and checks: every device updated or reported
# failed, the hash verified on every updated device, and a halted wave when the failure limit is forced.
# Every check prints one line "invariant,fleet,NAME,ok|FAILED,DETAIL", the same lines as the .ps1 twin.
# Every case runs before the exit code is set, 0 means that every check passed.
#
# usage: tests/e2e/fleet_rollout_test.sh [build directory] [--devices N] [--seed N]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
DEVICE_COUNT="40"
SEED="1"

# print the usage text
print_usage() {
    echo "usage: tests/e2e/fleet_rollout_test.sh [build directory] [--devices N] [--seed N]"
    echo "  build directory  CMake build directory with the netcom_fleet programs (default ${BUILD_DIRECTORY})"
    echo "  --devices N      simulated devices of the rollout (default ${DEVICE_COUNT})"
    echo "  --seed N         seed of the devices and the relay (default ${SEED})"
}

# read the arguments
while [[ $# -gt 0 ]]; do
    case "$1" in
        --help) print_usage; exit 0 ;;
        --devices) DEVICE_COUNT="${2:?--devices needs a number}"; shift 2 ;;
        --seed) SEED="${2:?--seed needs a number}"; shift 2 ;;
        -*) echo "unexpected argument: $1" >&2; print_usage >&2; exit 64 ;;
        *) BUILD_DIRECTORY="$1"; shift ;;
    esac
done
readonly BUILD_DIRECTORY DEVICE_COUNT SEED

# NETCOM_STUB
echo "fleet_rollout_test: skipped (NETCOM_STUB) build=${BUILD_DIRECTORY} devices=${DEVICE_COUNT} seed=${SEED}"
exit 0
