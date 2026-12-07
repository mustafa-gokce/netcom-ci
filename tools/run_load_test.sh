#!/bin/bash

#
# run_load_test.sh
#
# Run the load driver of a study at a size, sample its resident memory and summarise the report.
#
# The driver is the program netcom_<study>_load of the build directory; it takes --size smoke|full|soak and --seed N
# and prints the invariant and measured lines that tools/load_report.py reads.
# This script adds the machine lines and, once a second, the resident memory of the driver from /proc/<pid>/status.
# The soak size also checks that the resident memory stays within SOAK_BAND_PERCENT of its first sample.
# The report lands in the build directory, the exit code is 1 when an invariant failed; numbers never gate.
# A study whose apps directory does not exist yet is skipped with a line.
#
# usage: tools/run_load_test.sh <ledger|arena|jobq|fleet> --size smoke|full|soak [--seed N] [--build-dir DIR]
#

set -euo pipefail

# settings with overridable defaults
SOURCE_DIRECTORY="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
readonly SOURCE_DIRECTORY
BUILD_DIRECTORY="${BUILD_DIRECTORY:-${SOURCE_DIRECTORY}/build}"
SIZE=""
SEED="${SEED:-1}"
readonly SOAK_BAND_PERCENT="${SOAK_BAND_PERCENT:-25}"

# print the usage text
print_usage() {
    echo "usage: tools/run_load_test.sh <ledger|arena|jobq|fleet> --size smoke|full|soak [--seed N] [--build-dir DIR]"
    echo "  --size SIZE      size of the run: smoke for every push, full and soak for the nightly runs"
    echo "  --seed N         seed of the driver (default ${SEED})"
    echo "  --build-dir DIR  build directory with the load driver (default ${BUILD_DIRECTORY})"
    echo "  SOAK_BAND_PERCENT is the allowed growth of the resident memory in a soak run (default ${SOAK_BAND_PERCENT})"
}

# parse the arguments
STUDY=""
while [[ $# -gt 0 ]]; do
    case "$1" in
        --size) SIZE="$2"; shift 2 ;;
        --seed) SEED="$2"; shift 2 ;;
        --build-dir) BUILD_DIRECTORY="$2"; shift 2 ;;
        --help) print_usage; exit 0 ;;
        -*) echo "unknown option: $1" >&2; print_usage >&2; exit 64 ;;
        *)
            if [[ -n "${STUDY}" ]]; then
                echo "unexpected argument: $1" >&2
                print_usage >&2
                exit 64
            fi
            STUDY="$1"
            shift
            ;;
    esac
done
readonly BUILD_DIRECTORY
readonly SEED

# study and size must be known
case "${STUDY}" in
    ledger | arena | jobq | fleet) ;;
    *) echo "unknown study: '${STUDY}', expected ledger, arena, jobq or fleet" >&2; print_usage >&2; exit 64 ;;
esac
readonly STUDY
case "${SIZE}" in
    smoke | full | soak) ;;
    *) echo "unknown size: '${SIZE}', expected smoke, full or soak" >&2; print_usage >&2; exit 64 ;;
esac
readonly SIZE
if [[ ! "${SEED}" =~ ^[0-9]+$ ]]; then
    echo "--seed needs a number, got: ${SEED}" >&2
    exit 64
fi

# skip a study that does not exist yet
if [[ ! -d "${SOURCE_DIRECTORY}/apps/${STUDY}" ]]; then
    echo "skipped  ${STUDY} ${SIZE} (apps/${STUDY} does not exist yet)"
    exit 0
fi

# driver must be built
readonly DRIVER="${BUILD_DIRECTORY}/netcom_${STUDY}_load"
if [[ ! -x "${DRIVER}" ]]; then
    echo "${DRIVER} is not found or not executable" >&2
    exit 66
fi
readonly REPORT_FILE="${BUILD_DIRECTORY}/load_${STUDY}_${SIZE}_${SEED}.txt"

# get a value in KiB of the status file of a process, empty when the process is gone
get_memory_value() {
    local process_id="$1"
    local key="$2"
    awk -v key="${key}:" '$1 == key { print $2 }' "/proc/${process_id}/status" 2>/dev/null || true
}

# write the machine lines
{
    echo "machine,host,$(hostname)"
    echo "machine,cores,$(nproc)"
    echo "machine,compiler,$(grep -E '^CMAKE_CXX_COMPILER:' "${BUILD_DIRECTORY}/CMakeCache.txt" | cut -d= -f2)"
    echo "machine,build type,$(grep -E '^CMAKE_BUILD_TYPE:' "${BUILD_DIRECTORY}/CMakeCache.txt" | cut -d= -f2)"
} > "${REPORT_FILE}"

# run the driver and sample its resident memory once a second
"${DRIVER}" --size "${SIZE}" --seed "${SEED}" >> "${REPORT_FILE}" 2>&1 &
readonly DRIVER_PROCESS_ID=$!
first_memory=""
last_memory=""
peak_memory=""
while kill -0 "${DRIVER_PROCESS_ID}" 2>/dev/null; do
    memory="$(get_memory_value "${DRIVER_PROCESS_ID}" VmRSS)"
    peak="$(get_memory_value "${DRIVER_PROCESS_ID}" VmHWM)"
    if [[ -n "${memory}" ]]; then
        first_memory="${first_memory:-${memory}}"
        last_memory="${memory}"
        peak_memory="${peak}"
    fi
    sleep 1
done
driver_status=0
wait "${DRIVER_PROCESS_ID}" || driver_status=$?

# write the memory lines and the soak invariant
if [[ -n "${first_memory}" ]]; then
    {
        echo "measured,${STUDY},size=${SIZE},rss_first,${first_memory},KiB"
        echo "measured,${STUDY},size=${SIZE},rss_last,${last_memory},KiB"
        echo "measured,${STUDY},size=${SIZE},rss_peak,${peak_memory},KiB"
    } >> "${REPORT_FILE}"
fi
if [[ "${SIZE}" == "soak" ]]; then
    allowed_memory=$(( ${first_memory:-0} * (100 + SOAK_BAND_PERCENT) / 100 ))
    if [[ -n "${last_memory}" && "${last_memory}" -le "${allowed_memory}" ]]; then
        echo "invariant,${STUDY},memory flat,ok,${last_memory} KiB of at most ${allowed_memory} KiB" >> "${REPORT_FILE}"
    else
        echo "invariant,${STUDY},memory flat,FAILED,${last_memory:-none} KiB of at most ${allowed_memory} KiB" \
            >> "${REPORT_FILE}"
    fi
fi
if [[ "${driver_status}" != "0" ]]; then
    echo "invariant,${STUDY},driver exit,FAILED,exit code ${driver_status}" >> "${REPORT_FILE}"
fi

# summarise the report, a failed invariant fails the run
cat "${REPORT_FILE}"
python3 "${SOURCE_DIRECTORY}/tools/load_report.py" "${REPORT_FILE}" --study "${STUDY}"
