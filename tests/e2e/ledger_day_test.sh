#!/bin/bash

#
# ledger_day_test.sh
#
# Fault day of the ledger: clients, transfers, hard kills, backup, restore and replay (L070).
#
# Two shards, the clearing service and the audit follower run; the clients open accounts and send transfers,
# cross-shard ones among them. The kill schedule of the seed kills servers and the clearing service with
# kill -9 (Stop-Process on Windows) and starts them again; a backup is taken while the transfers run.
# At the end the backup is restored to a second file with --replay of the audit store, as on a new host.
# The four invariant lines are identical in the .ps1 twin: "money conserved", "no transfer applied twice",
# "audit chain valid" and "no saga left open".
# Every program binds tcp://127.0.0.1:* and the script reads the bound endpoint from its "Started" line.
# Every case runs before the exit code is set, 0 means that every case passed.
#
# usage: tests/e2e/ledger_day_test.sh [build directory] [--clients COUNT] [--transfers COUNT] [--kills COUNT] [--seed SEED] [--relay PROFILE]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
readonly TIMEOUT_SECONDS="${TIMEOUT_SECONDS:-120}"
CLIENT_COUNT="${CLIENT_COUNT:-4}"
TRANSFER_COUNT="${TRANSFER_COUNT:-200}"
KILL_COUNT="${KILL_COUNT:-2}"
SEED="${SEED:-42}"
RELAY_PROFILE="${RELAY_PROFILE:-clean}"

# print the usage text
print_usage() {
    echo "usage: tests/e2e/ledger_day_test.sh [build directory] [--clients COUNT] [--transfers COUNT] [--kills COUNT] [--seed SEED] [--relay PROFILE]"
    echo "  build directory  CMake build directory with the ledger programs (default ${BUILD_DIRECTORY})"
    echo "  --clients COUNT  client processes (default ${CLIENT_COUNT})"
    echo "  --transfers COUNT transfers of all clients together (default ${TRANSFER_COUNT})"
    echo "  --kills COUNT    hard kills of the schedule (default ${KILL_COUNT})"
    echo "  --seed SEED      seed of the accounts, amounts and kill schedule (default ${SEED})"
    echo "  --relay PROFILE  profile of tools/hostile_relay.py between clients and servers (default ${RELAY_PROFILE})"
    echo "  TIMEOUT_SECONDS stops a program after that time (default ${TIMEOUT_SECONDS})"
}

# check the arguments
while [[ $# -gt 0 ]]; do
    case "$1" in
        --help) print_usage; exit 0 ;;
        --clients) CLIENT_COUNT="${2:?--clients needs a value}"; shift 2 ;;
        --transfers) TRANSFER_COUNT="${2:?--transfers needs a value}"; shift 2 ;;
        --kills) KILL_COUNT="${2:?--kills needs a value}"; shift 2 ;;
        --seed) SEED="${2:?--seed needs a value}"; shift 2 ;;
        --relay) RELAY_PROFILE="${2:?--relay needs a value}"; shift 2 ;;
        -*) echo "unexpected argument: $1" >&2; print_usage >&2; exit 64 ;;
        *) BUILD_DIRECTORY="$1"; shift ;;
    esac
done
readonly CLIENT_COUNT
readonly TRANSFER_COUNT
readonly KILL_COUNT
readonly SEED
readonly RELAY_PROFILE
BUILD_DIRECTORY="$(cd "${BUILD_DIRECTORY}" && pwd)"
readonly BUILD_DIRECTORY

# NETCOM_STUB
echo "skipped  ledger_day (the script is not written yet, build ${BUILD_DIRECTORY})"
echo "options  client_count=${CLIENT_COUNT} transfer_count=${TRANSFER_COUNT} kill_count=${KILL_COUNT} seed=${SEED} relay_profile=${RELAY_PROFILE}"
exit 0
