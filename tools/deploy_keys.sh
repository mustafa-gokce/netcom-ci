#!/bin/bash

#
# deploy_keys.sh
#
# Install the key files of a netcom service from a source directory into its key directory with owner-only permissions.
#
# The library never changes permissions, so the deploy step does: the key directory gets 700, every secret key file
# (NAME.key_secret) and every ticket key file 600, every public key file (NAME.key) 644, all owned by the user that runs
# the script. An existing file is replaced only with --replace, the old one is kept as NAME.key_secret.previous until the
# rotation is over (docs/SECURITY.md, key rotation). A secret key that the source directory holds with permissions wider
# than 600 is refused, it may already have leaked. The script prints one line per installed file and never prints a key.
#
# usage: tools/deploy_keys.sh SOURCE_DIRECTORY KEY_DIRECTORY [--name NAME ...] [--ticket-key FILE] [--replace]
#

set -euo pipefail

# print the usage text
print_usage() {
    echo "usage: tools/deploy_keys.sh SOURCE_DIRECTORY KEY_DIRECTORY [--name NAME ...] [--ticket-key FILE] [--replace]"
    echo "  SOURCE_DIRECTORY  directory with the generated key files, such as the output of netcom_cli keygen"
    echo "  KEY_DIRECTORY     key directory of the service, created with 700 when it does not exist"
    echo "  --name NAME       key pair to install, such as arena_room, repeatable (default every pair of the source)"
    echo "  --ticket-key FILE ticket key file to install with 600 as well"
    echo "  --replace         replace existing files and keep the old secret key as NAME.key_secret.previous"
}

# parse the arguments
SOURCE_KEY_DIRECTORY=""
TARGET_KEY_DIRECTORY=""
NAMES=()
TICKET_KEY_FILE=""
REPLACE="false"
while [[ $# -gt 0 ]]; do
    case "$1" in
        --help) print_usage; exit 0 ;;
        --name) NAMES+=("${2:-}"); shift 2 || { print_usage >&2; exit 64; } ;;
        --ticket-key) TICKET_KEY_FILE="${2:-}"; shift 2 || { print_usage >&2; exit 64; } ;;
        --replace) REPLACE="true"; shift ;;
        -*) echo "unknown option: $1" >&2; print_usage >&2; exit 64 ;;
        *)
            if [[ -z "${SOURCE_KEY_DIRECTORY}" ]]; then
                SOURCE_KEY_DIRECTORY="$1"
            elif [[ -z "${TARGET_KEY_DIRECTORY}" ]]; then
                TARGET_KEY_DIRECTORY="$1"
            else
                echo "unexpected argument: $1" >&2
                print_usage >&2
                exit 64
            fi
            shift
            ;;
    esac
done
if [[ -z "${SOURCE_KEY_DIRECTORY}" || -z "${TARGET_KEY_DIRECTORY}" ]]; then
    echo "SOURCE_DIRECTORY and KEY_DIRECTORY are needed" >&2
    print_usage >&2
    exit 64
fi
readonly SOURCE_KEY_DIRECTORY TARGET_KEY_DIRECTORY TICKET_KEY_FILE REPLACE

# NETCOM_STUB
echo "deploy_keys.sh is not implemented yet (names: ${#NAMES[@]})" >&2
exit 1
