# 42 Draft RADIO and DISH

This example sends room snapshots of the arena over `udp://` from a `RADIO` to a `DISH` in a group of its room. It is
built only in the draft API build, because `RADIO` and `DISH` belong to the draft API of libzmq 4.3.5. The snapshot
sender refuses a datagram above the cap: about 1472 bytes of payload keep one snapshot in one Ethernet frame, and
8192 bytes with the group and its length byte is the buffer of the UDP engine of libzmq 4.3.5, which copies above it
without a check.

## Before you start

1. Watch lecture L107 "Optional: the ZeroMQ draft API, UDP snapshots with RADIO and DISH" (section S18).
2. Build the draft API tree: `tools/run_draft_api_test.sh`, or `NETCOM_TEST_DRAFT_API=ON cmake -S . -B build-drafts`
   and `NETCOM_TEST_DRAFT_API=ON cmake --build build-drafts`.
3. The program of this example is `build-drafts/netcom_example_42_draft_radio_dish`.

The steps of this guide are written with the example in L107.
