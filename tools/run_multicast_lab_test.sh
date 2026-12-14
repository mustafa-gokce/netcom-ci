#!/bin/bash

#
# run_multicast_lab_test.sh
#
# Run the multicast examples of a build inside the multicast lab and check what each case of the lectures claims.
#
# The script builds nothing. Each case runs an example with tools/multicast_lab.sh, so it never touches a real NIC:
#   udp   example 43 of a build with the draft API: a group without an interface and without a route is lost in
#         silence, the route delivers it, ZMQ_MULTICAST_LOOP 0 keeps the datagrams from the sending host on d0, and
#         netem drops datagrams that nothing repairs
# A case of an example that the build does not hold prints a skip line with its reason, never a silent pass.
# Every case prints "invariant,multicast,NAME,ok|FAILED,DETAIL", every count "measured,multicast,NAME,VALUE,UNIT" with
# the host, and --csv FILE writes one row per loss run: transport, loss percent, sent, received, host.
# The exit code is 1 when an invariant failed. Linux only, the lab needs unprivileged user namespaces and the modules
# dummy and sch_netem (docs/MULTICAST.md).
#
# usage: tools/run_multicast_lab_test.sh [build directory] [--build-dir DIR] [--loss PERCENT] [--csv FILE]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build-drafts}"
LOSS_PERCENT="10"
CSV_FILE=""
readonly LAB="${SOURCE_DIRECTORY}/tools/multicast_lab.sh"
HOST_NAME="$(hostname)"
readonly HOST_NAME

# print the usage text
print_usage() {
    echo "usage: tools/run_multicast_lab_test.sh [build directory] [--build-dir DIR] [--loss PERCENT] [--csv FILE]"
    echo "  build directory  CMake build directory with the multicast examples (default ${BUILD_DIRECTORY})"
    echo "  --build-dir DIR  the same as the build directory"
    echo "  --loss PERCENT   packets of lo that netem drops in the loss cases, 1 to 90 (default 10)"
    echo "  --csv FILE       write one row per loss run: transport,loss_percent,sent,received,host"
}

# stop with the usage when an option misses its value
require_value() {
    if [[ $# -lt 2 ]]; then
        echo "missing value of $1" >&2
        print_usage >&2
        exit 64
    fi
}

# parse the arguments
while [[ $# -gt 0 ]]; do
    case "$1" in
        --build-dir) require_value "$@"; BUILD_DIRECTORY="$2"; shift 2 ;;
        --loss) require_value "$@"; LOSS_PERCENT="$2"; shift 2 ;;
        --csv) require_value "$@"; CSV_FILE="$2"; shift 2 ;;
        --help) print_usage; exit 0 ;;
        -*) echo "unknown option: $1" >&2; print_usage >&2; exit 64 ;;
        *) BUILD_DIRECTORY="$1"; shift ;;
    esac
done
if [[ ! "${LOSS_PERCENT}" =~ ^[0-9]+$ ]] || ((LOSS_PERCENT < 1 || LOSS_PERCENT > 90)); then
    echo "--loss takes a whole percent from 1 to 90" >&2
    print_usage >&2
    exit 64
fi
if [[ ! -d "${BUILD_DIRECTORY}" ]]; then
    echo "build directory not found: ${BUILD_DIRECTORY}" >&2
    exit 66
fi
BUILD_DIRECTORY="$(cd "${BUILD_DIRECTORY}" && pwd)"
readonly BUILD_DIRECTORY LOSS_PERCENT CSV_FILE

# the log of every case stays in a work directory that the script removes on exit
WORK_DIRECTORY="$(mktemp -d)"
readonly WORK_DIRECTORY
trap 'rm -rf "${WORK_DIRECTORY}"' EXIT
FAILED_COUNT=0
CASE_COUNT=0
if [[ -n "${CSV_FILE}" ]]; then
    echo "transport,loss_percent,sent,received,host" > "${CSV_FILE}"
fi

# print the line of an invariant and count a failure
print_invariant() {
    local name="$1"
    local passed="$2"
    local detail="$3"
    CASE_COUNT=$((CASE_COUNT + 1))
    if [[ "${passed}" == "yes" ]]; then
        echo "invariant,multicast,${name},ok,${detail}"
        return
    fi
    FAILED_COUNT=$((FAILED_COUNT + 1))
    echo "invariant,multicast,${name},FAILED,${detail}"
}

# run a command of the lab, keep its output in the log of the case and expose its exit code
run_case() {
    local log_file="$1"
    shift
    local status=0
    "$@" > "${log_file}" 2>&1 || status=$?
    echo "${status}"
}

# print a loss run as a measured line and a row of the CSV file
print_loss_run() {
    local transport="$1"
    local sent="$2"
    local received="$3"
    echo "measured,multicast,${transport} loss ${LOSS_PERCENT} percent,${received} of ${sent},messages on ${HOST_NAME}"
    if [[ -n "${CSV_FILE}" ]]; then
        echo "${transport},${LOSS_PERCENT},${sent},${received},${HOST_NAME}" >> "${CSV_FILE}"
    fi
}

# the lab must start, or no case can run
if ! "${LAB}" show > "${WORK_DIRECTORY}/show.log" 2>&1; then
    cat "${WORK_DIRECTORY}/show.log" >&2
    echo "the multicast lab does not start on this host, no case ran" >&2
    exit 69
fi

# udp: RADIO and DISH of example 43
RADIO_DISH="${BUILD_DIRECTORY}/netcom_example_43_multicast_radio_dish"
if [[ ! -x "${RADIO_DISH}" ]]; then
    echo "skipped  udp cases: ${RADIO_DISH} is not built, the build has no draft API"
else
    log="${WORK_DIRECTORY}/udp_no_route.log"
    status="$(run_case "${log}" "${LAB}" run --no-route -- "${RADIO_DISH}" --mode lab --no-interface)"
    if [[ "${status}" == "1" ]] && grep -q "^  first DISH: room.7. 0," "${log}" \
       && grep -q "^PASS two DISHes joined" "${log}"; then
        print_invariant "udp without a route" yes "every call succeeded and the DISHes received nothing, exit ${status}"
    else
        print_invariant "udp without a route" no "exit ${status}, expected 1 with no snapshot received"
    fi

    log="${WORK_DIRECTORY}/udp_route.log"
    status="$(run_case "${log}" "${LAB}" run -- "${RADIO_DISH}" --mode lab --no-interface)"
    if [[ "${status}" == "0" ]] && grep -q "^  first DISH: room.7. 20," "${log}"; then
        print_invariant "udp with the route" yes "the route of the lab delivers the group without an interface"
    else
        print_invariant "udp with the route" no "exit ${status}, expected 0 with 20 snapshots on each DISH"
    fi

    log="${WORK_DIRECTORY}/udp_loop_off.log"
    status="$(run_case "${log}" "${LAB}" run -- "${RADIO_DISH}" --mode loop-off)"
    if [[ "${status}" == "0" ]] && grep -q "^ZMQ_MULTICAST_LOOP 0: the DISH received 0 of" "${log}"; then
        print_invariant "udp loop 0 on d0" yes "a DISH of the sending host receives nothing on d0 with the loop off"
    else
        print_invariant "udp loop 0 on d0" no "exit ${status}, expected 0 with nothing received with the loop off"
    fi

    log="${WORK_DIRECTORY}/udp_loss.log"
    status="$(run_case "${log}" "${LAB}" run --loss "${LOSS_PERCENT}" -- "${RADIO_DISH}" --mode loss)"
    counts="$(sed -n 's/^radio sent \([0-9]*\), dish received \([0-9]*\)$/\1 \2/p' "${log}")"
    sent="${counts% *}"
    received="${counts#* }"
    if [[ "${status}" == "0" && -n "${counts}" ]] && ((received > 0 && received < sent)); then
        print_invariant "udp netem loss" yes "netem dropped datagrams and nothing repaired them, ${received} of ${sent}"
        print_loss_run udp "${sent}" "${received}"
    else
        print_invariant "udp netem loss" no "exit ${status}, counts '${counts}', expected some but not all received"
    fi
fi

# report the result
if ((CASE_COUNT == 0)); then
    echo "result   no case ran: the build directory holds no multicast example"
    exit 0
fi
echo "result   passed=$((CASE_COUNT - FAILED_COUNT)) failed=${FAILED_COUNT}"
if ((FAILED_COUNT != 0)); then
    exit 1
fi
exit 0
