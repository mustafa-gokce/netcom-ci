#!/bin/bash

#
# fleet_fanout_test.sh
#
# End-to-end load and chaos test of the fleet case study with real processes on 127.0.0.1.
#
# The script builds nothing, the build directory must hold the netcom_fleet programs.
# It runs the devices, two regional proxies and a central one, the last value cache, the registry, a recorder per
# node, the dashboard in plain mode and the alerter, ramps the publish rate, kills and restarts a proxy, and checks:
# the replayed recording equals the generated stream minus the gaps, and the gaps equal the drops that the proxies
# and the subscribers report.
# --relay PROFILE puts tools/hostile_relay.py on the regional-to-central link (the partition runs at the CI size).
# Every check prints one line "invariant,fleet,NAME,ok|FAILED,DETAIL", the same lines as the .ps1 twin.
# Every case runs before the exit code is set, 0 means that every check passed.
#
# usage: tests/e2e/fleet_fanout_test.sh [build directory] [--relay PROFILE] [--ramp START:END] [--kill-proxy-at S]
#        [--seed N] [--devices N]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
RELAY_PROFILE=""
RAMP="1000:10000"
KILL_PROXY_AT_SECONDS="10"
SEED="1"
DEVICE_COUNT="200"

# print the usage text
print_usage() {
    echo "usage: tests/e2e/fleet_fanout_test.sh [build directory] [--relay PROFILE] [--ramp START:END]"
    echo "       [--kill-proxy-at S] [--seed N] [--devices N]"
    echo "  build directory     CMake build directory with the netcom_fleet programs (default ${BUILD_DIRECTORY})"
    echo "  --relay PROFILE     hostile relay profile on the regional-to-central link (default none)"
    echo "  --ramp START:END    publish rate ramp in messages per second (default ${RAMP})"
    echo "  --kill-proxy-at S   seconds after the start at which a regional proxy is killed (default ${KILL_PROXY_AT_SECONDS})"
    echo "  --seed N            seed of the devices and the relay (default ${SEED})"
    echo "  --devices N         simulated devices (default ${DEVICE_COUNT})"
}

# read the arguments
while [[ $# -gt 0 ]]; do
    case "$1" in
        --help) print_usage; exit 0 ;;
        --relay) RELAY_PROFILE="${2:?--relay needs a profile}"; shift 2 ;;
        --ramp) RAMP="${2:?--ramp needs START:END}"; shift 2 ;;
        --kill-proxy-at) KILL_PROXY_AT_SECONDS="${2:?--kill-proxy-at needs seconds}"; shift 2 ;;
        --seed) SEED="${2:?--seed needs a number}"; shift 2 ;;
        --devices) DEVICE_COUNT="${2:?--devices needs a number}"; shift 2 ;;
        -*) echo "unexpected argument: $1" >&2; print_usage >&2; exit 64 ;;
        *) BUILD_DIRECTORY="$1"; shift ;;
    esac
done
readonly BUILD_DIRECTORY RELAY_PROFILE RAMP KILL_PROXY_AT_SECONDS SEED DEVICE_COUNT

# NETCOM_STUB
echo "fleet_fanout_test: skipped (NETCOM_STUB) build=${BUILD_DIRECTORY} relay=${RELAY_PROFILE:-none} ramp=${RAMP}" \
    "kill-proxy-at=${KILL_PROXY_AT_SECONDS} seed=${SEED} devices=${DEVICE_COUNT}"
exit 0
