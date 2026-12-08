# Interop test and the Python fleet subscriber

`interop_test.py` checks the bytes of netcom against the two Python packages that other programs use to talk to it:
[msgpack](https://pypi.org/project/msgpack/) for MessagePack and [pyzmq](https://pypi.org/project/pyzmq/) for ZeroMQ.
This directory is the only place of netcom with pip packages. Every other script of `tools/` and `fuzz/` uses the
Python standard library only, and `tools/msgpack_reference.py` is the reference codec of the C++ tests.

## Install the packages

The packages are pinned with the SHA-256 of their files on PyPI, so pip refuses a file that differs from the one that
was tested. Install them in a virtual environment inside the build directory, never into the system Python. The pinned
wheels exist for CPython 3.10 to 3.13 on Linux (x86_64) and Windows (x64).

On Linux:

```
python3 -m venv build/venv
build/venv/bin/pip install --require-hashes -r tools/interop/requirements.txt
```

On Windows with MinGW, in PowerShell:

```
py -3.12 -m venv build\venv
build\venv\Scripts\pip install --require-hashes -r tools\interop\requirements.txt
```

## Run the test

Build netcom first, then give the script the build directory:

```
build/venv/bin/python tools/interop/interop_test.py build
```

It prints the versions under test, one line per case and the counts. Every case is `ok`, `FAILED` with the reason or
`skipped` with the reason. The exit code is `0` when no case failed and `1` when one did or the packages are missing.

## The cases

| Cases | What they check |
|-------|-----------------|
| golden format | Every file of `tests/test_data/format`: pip msgpack decodes the value that the reference names, writes the same bytes where the file is in its shortest form, and refuses every rejected input |
| golden protocol | Every released envelope of `tests/test_data/protocol`: its five fields, its body and its bytes |
| value matrix | The boundary values of integers, lengths, floats, NaN, empty containers, nesting, timestamps in the three layouts and before 1970, an unknown extension type and non-ASCII text, written by one codec and read by the other in both directions |
| python surprises | The behaviour of pip msgpack that a C++ peer must know, see below |
| journal | Files of `netcom_example_29_message_journal` read by pip msgpack and `binascii.crc32`; files written by Python read and continued by the example, a torn tail included |
| zeromq REQ/REP | A pyzmq `REQ` socket asks the `ControlServer` of `netcom_example_33_heartbeat_control` for its statistics and sends it a message type that it does not implement |
| zeromq others | `DEALER`/`ROUTER` envelopes, `PUB`/`SUB` topics and CURVE need `netcom_cli`; until it is built they report `skipped` with the reason |

The golden files tie the three codecs together: the C++ tests prove that msgpack-c reads and writes them, this test
proves that pip msgpack does.

## Python surprises

- A tuple comes back as a list.
- A float 32 of C++ comes back as a Python float, which is a float 64: `0.1f` is read as `0.10000000149011612`.
- `strict_map_key` is on by default and refuses map keys other than `str` and `bytes`, such as integer keys.
- The limits `max_str_len`, `max_bin_len`, `max_array_len`, `max_map_len` and `max_ext_len` refuse a larger object
  with a `ValueError`, like the limits of netcom. `max_buffer_size` of an `Unpacker` raises `BufferFull` instead.
- `ExtType` holds only the types 0 to 127. A reserved type other than the timestamp `-1` needs an `ext_hook`.
- A map with a duplicate key is not an error, the last value wins.
- An integer above 64 bits can not be written, `packb` raises `OverflowError`.

## The fleet subscriber

`fleet_subscriber.py` is a client of another language for the fleet case study: it subscribes to the public XPUB of
`netcom_fleet_proxy` or to the last value cache of `netcom_fleet_cache` with pyzmq and reads every message with pip
msgpack alone, no netcom code involved:

```
build/venv/bin/python tools/interop/fleet_subscriber.py tcp://127.0.0.1:5562 site1.
build/venv/bin/python tools/interop/fleet_subscriber.py tcp://127.0.0.1:5564 site1.dev0001. --count 20
build/venv/bin/python tools/interop/fleet_subscriber.py tcp://127.0.0.1:5562 --seconds 10
```

The first argument is the endpoint, the second the topic prefix (empty for every topic). The script decodes the topic
frame, the envelope array `[version, type, request id, sent time, body]` and the body of a `SAMPLE` as
`[sensor kind, sample time as timestamp extension -1, value, quality flags]`, where an integer value is divided by the
factor of its sensor kind. It prints one line per sample with the topic, the UTC time, the sensor, the value and the
flags.

The request id of a publication is the sequence of its topic, so the script counts the gaps of every topic like
netcom's `SequenceTracker`: a jump forward is a gap, sequence 1 after a later one is a restarted publisher, an older one
is a duplicate and is dropped. An envelope of another message type, an unknown sensor kind or a body that does not read
is counted as skipped and never stops the script.

The decoder has the default message limits of netcom (`max_str_len`, `max_bin_len`, `max_array_len`, `max_map_len`,
`max_ext_len` and `MAXMSGSIZE` on the socket), so a hostile peer can not make it allocate more than a netcom program.

It stops after `--count` samples, after `--seconds`, or on Ctrl-C, and then prints the counts: `samples`, `skipped`,
`gaps`, `duplicates`, `restarts` and one `gaps <topic>` line per topic that missed messages. The exit code is `0` when at
least one sample arrived and `1` when none did, the endpoint can not be used or the packages are missing.

## Update a pin

Take the new version and the SHA-256 of its files from `https://pypi.org/pypi/<package>/<version>/json`, replace the
version and the hashes in `requirements.txt`, install them in a new venv and run the test.
