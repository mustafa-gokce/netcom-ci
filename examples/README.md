# netcom examples

Small Standalone Programs with Step-by-Step Guides

Every example is one short program in the `examples/` directory with a guide of the same name next to it. The
guide says which lecture to watch first, builds and runs the program, walks through the source step by step,
explains the output and ends with changes to try. Examples 01 to 19 use ZeroMQ through the libzmq C API,
cppzmq and the transport library of netcom, examples 20 to 28 use msgpack-c, and examples 29 to 36 use the
message, transport, security and patterns libraries of netcom. Every example runs in one process on the
loopback interface or on inproc, builds and runs on Linux and on Windows, and ends by itself.

An example exits with 0 when its result is as expected, with 1 when it is not, and with 64 for a wrong command
line. The examples runner `tools/run_examples.sh` (`tools/run_examples.ps1` on Windows) runs every built example
with the arguments of the column "Runner arguments", where SECONDS stands for its run time.

## Examples

| Example | Watch first | Runner arguments | Title | What it shows | Guide and source |
|---|---|---|---|---|---|
| 01_hello_c_api | L010 |  | Hello C API | A REQ and a REP in one process through the libzmq C API, every return value checked | [guide](01_hello_c_api.md), [source](01_hello_c_api.cpp) |
| 02_hello_cppzmq | L010 |  | Hello cppzmq | The same round trip through cppzmq, with the exception that a failed call throws | [guide](02_hello_cppzmq.md), [source](02_hello_cppzmq.cpp) |
| 03_context_lifecycle | L011 |  | Context Lifecycle | Bind, connect, close and terminate in the right order, linger and the ETERM of a blocked call | [guide](03_context_lifecycle.md), [source](03_context_lifecycle.cpp) |
| 04_messages_buffers | L012 |  | Messages and Buffers | message_t, send and receive results, zero-copy with a free function and the netcom Socket boundary | [guide](04_messages_buffers.md), [source](04_messages_buffers.cpp) |
| 05_transports | L013 |  | Transports | inproc, ipc where the platform has it and tcp with a wildcard port that the system picks | [guide](05_transports.md), [source](05_transports.cpp) |
| 06_multipart_envelopes | L014 |  | Multipart Envelopes | Frames of one message, routing id frames and the empty delimiter of a REQ envelope | [guide](06_multipart_envelopes.md), [source](06_multipart_envelopes.cpp) |
| 07_req_rep | L015 |  | REQ and REP | The lock-step state machine, the EFSM of a second send and the timeout recovery | [guide](07_req_rep.md), [source](07_req_rep.cpp) |
| 08_dealer_router | L016 |  | DEALER and ROUTER | Requests in flight, routing by identity and the EHOSTUNREACH of router mandatory | [guide](08_dealer_router.md), [source](08_dealer_router.cpp) |
| 09_pub_sub | L017 |  | Publish and Subscribe | Topics as byte prefixes, the empty subscription and the messages a slow joiner misses | [guide](09_pub_sub.md), [source](09_pub_sub.cpp) |
| 10_xpub_sync_start | L017 |  | XPUB Synchronized Start | A publisher that waits for the first subscription on an XPUB before it sends | [guide](10_xpub_sync_start.md), [source](10_xpub_sync_start.cpp) |
| 11_pipeline | L018 |  | Pipeline | A ventilator, workers and a sink on PUSH and PULL with a kill signal at the end | [guide](11_pipeline.md), [source](11_pipeline.cpp) |
| 12_pair_threads | L018 |  | PAIR Threads | Two threads joined by an inproc PAIR, the netcom ThreadPipe with STOP and STATUS | [guide](12_pair_threads.md), [source](12_pair_threads.cpp) |
| 13_threaded_server | L018 |  | Threaded Server | A ROUTER front, an inproc DEALER back and worker threads with a socket each | [guide](13_threaded_server.md), [source](13_threaded_server.cpp) |
| 14_stream_http | L019 |  | STREAM HTTP | A STREAM socket that answers a raw TCP client with an HTTP reply | [guide](14_stream_http.md), [source](14_stream_http.cpp) |
| 15_backpressure | L023 |  | Backpressure | High-water marks, a non-blocking send that returns WOULD_BLOCK and the conflate option | [guide](15_backpressure.md), [source](15_backpressure.cpp) |
| 16_heartbeats | L024 |  | Heartbeats | ZMTP heartbeats, the handshake timeout and a dead peer found without application traffic | [guide](16_heartbeats.md), [source](16_heartbeats.cpp) |
| 17_poll_and_timers | L025 |  | Poll and Timers | zmq::poll over two sockets, zmq::timers and a clean stop on Ctrl-C | [guide](17_poll_and_timers.md), [source](17_poll_and_timers.cpp) |
| 18_reactor | L026 | `--seconds SECONDS` | Reactor | The netcom Reactor and GenericWorker with one socket per thread and timers on the Clock | [guide](18_reactor.md), [source](18_reactor.cpp) |
| 19_monitor | L027 |  | Monitor | Every event of a monitored socket, among them the doubling reconnect intervals | [guide](19_monitor.md), [source](19_monitor.cpp) |
| 20_msgpack_scalars | L030 |  | MessagePack Scalars | The first byte of nil, booleans, integers and floats in hex, one line each | [guide](20_msgpack_scalars.md), [source](20_msgpack_scalars.cpp) |
| 21_msgpack_containers | L031 |  | MessagePack Containers | Strings, binaries, extensions, timestamps, arrays and maps byte by byte | [guide](21_msgpack_containers.md), [source](21_msgpack_containers.cpp) |
| 22_msgpack_pack | L033 |  | MessagePack Pack | Every pack call of the packer, the buffer family and a vrefbuffer sent as a multipart message | [guide](22_msgpack_pack.md), [source](22_msgpack_pack.cpp) |
| 23_msgpack_unpack | L034 |  | MessagePack Unpack | object_handle, object and zone, the lifetimes, the exceptions and the unpack limits | [guide](23_msgpack_unpack.md), [source](23_msgpack_unpack.cpp) |
| 24_msgpack_stream_visitor | L035 |  | MessagePack Stream and Visitor | The streaming unpacker fed in chunks and a parse visitor that stops early | [guide](24_msgpack_stream_visitor.md), [source](24_msgpack_stream_visitor.cpp) |
| 25_msgpack_define | L036 |  | MessagePack Define | MSGPACK_DEFINE as an array and as a map, each round trip checked by the program | [guide](25_msgpack_define.md), [source](25_msgpack_define.cpp) |
| 26_msgpack_std_adaptors | L036 |  | MessagePack Standard Adaptors | The adaptors of the standard containers, std::optional and std::variant, checked round trips | [guide](26_msgpack_std_adaptors.md), [source](26_msgpack_std_adaptors.cpp) |
| 27_msgpack_custom_adaptor | L037 |  | MessagePack Custom Adaptor | Adaptors for a strong id, money as extension 1 and an enum, checked round trips | [guide](27_msgpack_custom_adaptor.md), [source](27_msgpack_custom_adaptor.cpp) |
| 28_msgpack_dynamic | L037 |  | MessagePack Dynamic | Dynamic objects of unknown layout walked by their type, checked round trips | [guide](28_msgpack_dynamic.md), [source](28_msgpack_dynamic.cpp) |
| 29_message_journal | L042 |  | Message Journal | Records appended with their CRC32, a torn tail and the stream reader that skips it | [guide](29_message_journal.md), [source](29_message_journal.cpp) |
| 30_request_client | L043 |  | Request Client | Timeouts, retries with the delays of a fixed seed, failover and the retry report | [guide](30_request_client.md), [source](30_request_client.cpp) |
| 31_router_server | L044 |  | Router Server | A RouterServer with peer limits and a WorkerPool that balances requests over threads | [guide](31_router_server.md), [source](31_router_server.cpp) |
| 32_pub_sub_proxy | L045 |  | Publish-Subscribe Proxy | Publisher and Subscriber through a steerable Proxy, sequence gaps and the proxy counters | [guide](32_pub_sub_proxy.md), [source](32_pub_sub_proxy.cpp) |
| 33_heartbeat_control | L046 | `--seconds SECONDS` | Heartbeat and Control | A HeartbeatTracker that expires a silent peer and a ControlServer stopped by a ControlClient | [guide](33_heartbeat_control.md), [source](33_heartbeat_control.cpp) |
| 34_curve | L053 |  | CURVE | Key pairs, Z85 text, key files and a client that pins the public key of its server | [guide](34_curve.md), [source](34_curve.cpp) |
| 35_zap | L054 |  | ZAP | A ZapHandler with an AccessPolicy that allows one key, denies another and names the peer | [guide](35_zap.md), [source](35_zap.cpp) |
| 36_benchmarks | L055 |  | Benchmarks | Latency, throughput and codec cost with small default sizes, allocations counted | [guide](36_benchmarks.md), [source](36_benchmarks.cpp) |
