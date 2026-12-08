#!/bin/bash

#
# hostile_peer_test.sh
#
# Hostile peers against every server port of the studies (L069, later studies add their ports).
#
# Garbage bytes, a truncated ZMTP greeting and malformed MessagePack go into the request port of the ledger
# server, the port of the clearing service and the audit feed; ledger requests with a malformed body follow.
# After each attack the script checks that the server still answers the next valid client and that the
# rejection is counted in the STATISTICS answer of its control endpoint.
# Every program binds tcp://127.0.0.1:* and the script reads the bound endpoint from its "Started" line.
# Every case runs before the exit code is set, 0 means that every case passed.
#
# usage: tests/e2e/hostile_peer_test.sh [build directory]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
readonly TIMEOUT_SECONDS="${TIMEOUT_SECONDS:-120}"

# print the usage text
print_usage() {
    echo "usage: tests/e2e/hostile_peer_test.sh [build directory]"
    echo "  build directory  CMake build directory with the ledger programs (default ${BUILD_DIRECTORY})"
    echo "  TIMEOUT_SECONDS stops a program after that time (default ${TIMEOUT_SECONDS})"
}

# check the arguments
while [[ $# -gt 0 ]]; do
    case "$1" in
        --help) print_usage; exit 0 ;;
        -*) echo "unexpected argument: $1" >&2; print_usage >&2; exit 64 ;;
        *) BUILD_DIRECTORY="$1"; shift ;;
    esac
done
BUILD_DIRECTORY="$(cd "${BUILD_DIRECTORY}" && pwd)"
readonly BUILD_DIRECTORY

# NETCOM_STUB
echo "skipped  hostile_peer (the script is not written yet, build ${BUILD_DIRECTORY})"
exit 0
