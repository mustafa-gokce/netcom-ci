"""Subscribe to the fleetscope telemetry with pyzmq and pip msgpack, the client of another language.

    build/venv/bin/python tools/interop/fleet_subscriber.py tcp://127.0.0.1:5562 site1.

The first argument is the public XPUB of netcom_fleet_proxy or the last value cache, the second the topic prefix.
The packages of requirements.txt are installed once in a venv (see README.md). The script decodes every message of the
prefix with pip msgpack alone: the topic frame, the envelope array [version, type, request id, sent time, body] and the
body of a SAMPLE as [sensor kind, sample time as timestamp extension -1, value, quality flags]. It prints one line per
sample, topic, time, value and flags, counts the gaps of every topic from the request id, which is the sequence of the
topic, and prints the counts when it stops: after --count samples, after --seconds, or on Ctrl-C.
An envelope of another message type or a body it does not read is counted as skipped, never an error.
The exit code is 0 when it received at least one sample, 1 when none arrived or the pip packages are missing.
"""

import argparse
import sys

# the pip packages of requirements.txt, main reports when they are missing
try:
    import msgpack
    import zmq
    MISSING_PACKAGE = None
except ImportError as error:
    MISSING_PACKAGE = str(error)

# message type of a SAMPLE envelope, FleetMessageType::SAMPLE of apps/fleet/include/FleetDefinitions.h
SAMPLE_MESSAGE_TYPE = 0x0301

# envelope version that the script reads
ENVELOPE_VERSION = 1


def main():
    """Subscribe, print the samples and the counts, return 0 when a sample arrived."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('endpoint', help='public XPUB of the proxy or of the last value cache, such as '
                                         'tcp://127.0.0.1:5562')
    parser.add_argument('prefix', nargs='?', default='', help='topic prefix of the subscription, such as site1.')
    parser.add_argument('--count', type=int, default=0, help='samples after which the script stops, 0 for no limit')
    parser.add_argument('--seconds', type=float, default=0.0, help='seconds after which the script stops, 0 for no '
                                                                  'limit')
    arguments = parser.parse_args()

    # the pip packages must be installed
    if MISSING_PACKAGE is not None:
        print('fleet_subscriber: %s, install tools/interop/requirements.txt in a venv' % MISSING_PACKAGE,
              file=sys.stderr)
        return 1

    # NETCOM_STUB
    print('fleet_subscriber: not built yet (NETCOM_STUB) %s %s' % (arguments.endpoint, arguments.prefix),
          file=sys.stderr)
    return 1


if __name__ == '__main__':
    sys.exit(main())
