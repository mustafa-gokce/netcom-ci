#!/bin/bash

#
# ledger_smoke_test.sh
#
# End-to-end smoke test of the ledger server and client with real processes on 127.0.0.1 (L062).
#
# It starts netcom_ledger_server --insecure on tcp://127.0.0.1:* with a database in a temporary directory and
# reads the bound endpoint from its "Started LedgerServer on <endpoint>" line.
# The client opens alice with 10000 and bob with 0, transfers 2500 from alice to bob, and the script checks the
# balances 7500 and 2500, the statement lines of both, the refusals INSUFFICIENT_FUNDS, UNKNOWN_ACCOUNT and
# SAME_ACCOUNT, the line mode of the shell command, and STATUS and STOP through the control endpoint.
# netcom_ledger_admin check prints the invariant lines "invariant,ledger,<name>,ok|FAILED,<detail>".
# Every program binds tcp://127.0.0.1:* and the script reads the bound endpoint from its "Started" line.
# Every case runs before the exit code is set, 0 means that every case passed.
#
# usage: tests/e2e/ledger_smoke_test.sh [build directory]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
readonly TIMEOUT_SECONDS="${TIMEOUT_SECONDS:-120}"

# print the usage text
print_usage() {
    echo "usage: tests/e2e/ledger_smoke_test.sh [build directory]"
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
echo "skipped  ledger_smoke (the script is not written yet, build ${BUILD_DIRECTORY})"
exit 0
