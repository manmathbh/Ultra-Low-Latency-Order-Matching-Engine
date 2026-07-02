# Ultra-Low Latency Order Matching Engine

C++20 prototype of a single-threaded matching engine with an SPSC lock-free ring buffer for passing orders from a producer thread to the matching thread.

## Current Phase

Phase 2 prototype:

- macOS Clang build optimized with `-O3`, `-mcpu=native`, and LTO
- fixed-capacity order and trade types
- header-only matching engine skeleton
- SPSC ring buffer using atomic indices and acquire/release memory ordering
- producer thread simulation with main-thread consumption

## Build

```sh
make
```

## Run

```sh
make run
```

Expected smoke output:

```text
trades=50000
bids=0
asks=0
```

## Notes

The project is currently a working prototype, not a complete production exchange engine. Future phases should add deterministic tests, cancel/modify support, latency benchmarks, allocation checks, and a more efficient price-level order book.
