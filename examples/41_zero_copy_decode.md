# 41 Zero-Copy Decode

This example sends a large result in chunks under a credit window and decodes every chunk by reference, straight from the `zmq::message_t` that carries it. The header of a chunk is packed into a `msgpack::vrefbuffer`, the body of the chunk travels as its own frame without a copy, and the receiver grants more credit as it consumes the chunks. With `--hwm-only` the sender pushes every chunk at once and the high-water mark holds them instead.

<!-- NETCOM_STUB: the steps below are written with the example in lecture L079 -->

## What you will learn

- How a credit window granted by the receiver bounds the memory of a large transfer, and what the high-water mark alone does instead.
- How a `zmq::message_t` with a free function sends a buffer without a copy, and who frees it when.
- How `msgpack::unpack` with a reference function decodes a chunk by reference, and why the views must not outlive the message.
- Why the library copies by default: `MessageReader` copies strings and binaries into its zone, so no view outlives its frame. This example calls `msgpack::unpack` outside that boundary, which is its teaching exception in `tools/analysis/style_exceptions.txt`.

## Before you start

1. Watch lecture L079 "Large results: chunks, credit-based flow control and zero-copy sends" (section S16).
2. Install the build tools once: `sudo apt install build-essential cmake ninja-build python3 git`. The steps of README.md, section "Building the project", also cover Windows with MinGW.
3. Open a terminal and go to the source directory of netcom, the directory that holds `CMakeLists.txt`.
4. If you cloned the repository just now, fetch its submodules once: `git submodule update --init --recursive`
5. Configure the build: `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug`
6. Build every program: `cmake --build build`
7. The program of this example is `build/netcom_example_41_zero_copy_decode`.

To build only this example, run `cmake --build build --target netcom_example_41_zero_copy_decode`.

## Run it

```
./build/netcom_example_41_zero_copy_decode
./build/netcom_example_41_zero_copy_decode --chunks 1000 --hwm-only
```
