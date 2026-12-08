"""Write the golden files and the fuzz seeds of the ledger messages with the reference MessagePack implementation.

    python3 tools/ledger_reference.py --self-test
    python3 tools/ledger_reference.py --golden DIRECTORY      (tests/test_data/ledger/*.msgpack)
    python3 tools/ledger_reference.py --corpus DIRECTORY      (fuzz/corpus/ledger_messages/)
    python3 tools/ledger_reference.py --repository DIRECTORY  (both below the root of a repository)
    python3 tools/ledger_reference.py --list

The layouts are the ledger chapter of docs/PROTOCOL.md: every message is an array of its fields in wire order, money is
the extension type 1 of 11 bytes (the amount in minor units as a big-endian int64, then the three ASCII letters of the
currency code), times are the timestamp extension -1. The bytes come from tools/msgpack_reference.py, which shares no
code with msgpack-c, so tests/test_LedgerMessages.cpp compares the C++ encoder with an independent one.
A seed of fuzz/fuzz_LedgerMessages.cpp starts with the two bytes of the message type, big-endian, then the body.
A file is written only when its bytes changed.
"""

import argparse
import os
import sys

# directory of the reference tool
TOOLS_DIRECTORY = os.path.dirname(os.path.abspath(__file__))


def parse_arguments():
    """Parse the command line."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--self-test', action='store_true', help='run the built-in checks')
    parser.add_argument('--golden', metavar='DIRECTORY', help='write the golden files of the ledger messages')
    parser.add_argument('--corpus', metavar='DIRECTORY', help='write the seed corpus of fuzz_LedgerMessages')
    parser.add_argument('--repository', metavar='DIRECTORY',
                        help='write golden files and corpus below the root of a repository')
    parser.add_argument('--list', action='store_true', help='list the golden files and the seeds')
    return parser, parser.parse_args()


def main():
    """Run the mode of the command line."""
    parser, arguments = parse_arguments()
    if arguments.self_test:
        # NETCOM_STUB
        print('ledger_reference: self test not written yet')
        return 0
    if arguments.golden is None and arguments.corpus is None and arguments.repository is None and not arguments.list:
        parser.print_help()
        return 2
    # NETCOM_STUB
    print('ledger_reference: not written yet', file=sys.stderr)
    return 1


if __name__ == '__main__':
    sys.exit(main())
