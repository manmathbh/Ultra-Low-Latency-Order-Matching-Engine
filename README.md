# Ultra-Low Latency Order Matching Engine

C++20 system design project that models the critical path of a high-frequency trading order matching engine. The focus is deterministic matching, fixed-capacity memory, single-consumer execution, and low-overhead handoff from a producer thread through an SPSC lock-free ring buffer.

## Design Goals

- Zero dynamic allocation on the matching critical path
- Single matching thread for deterministic order-book mutation
- SPSC lock-free queue between producer and matching engine
- Cache-line separation for queue cursors and data cells (128 bytes on Apple Silicon, 64 elsewhere)
- Price-time priority for limit orders
- Fixed-capacity storage with explicit full states: if one order fills the trade buffer while it could still match, the rest is cancelled and `TrdFull` is returned, so the book never stays crossed
- macOS Apple Silicon friendly Clang build flags

## Architecture

```text
Producer Thread
  |
  |  ome::Ord
  v
SPSC Ring Buffer
  |
  |  lock-free pop
  v
Matching Thread
  |
  |  ome::Trd[]
  v
Trade Output
```

The producer simulates a network/gateway thread receiving orders. The main thread owns the matching engine and consumes orders from the ring buffer. This keeps book mutation single-threaded while still demonstrating a kernel-free handoff path.

## Implemented

- `ome::Ord`, `ome::Trd`, compact typed aliases
- Limit order matching
- Buy/sell books with fixed capacity
- Price-time priority
- Partial fills
- IOC handling
- Cancel by order ID
- Symbol isolation
- SPSC ring buffer with `std::atomic<size_t>`
- Acquire/release/relaxed memory ordering
- Power-of-two ring capacity and bit-mask wrap-around
- Deterministic unit-style tests
- Latency benchmark smoke target

## Build

```sh
make
```

The Makefile uses:

```text
-std=c++20 -O3 -mcpu=native -flto -fno-exceptions -fno-rtti
```

## Run Demo

```sh
make run
```

Expected output:

```text
trades=50000
bids=0
asks=0
```

## Run Tests

```sh
make test
```

Expected output:

```text
tests=pass
```

## Run Benchmark

```sh
make bench
```

The benchmark sends 1,000,000 alternating crossing orders directly into the matching engine and prints total nanoseconds plus average nanoseconds per order.

## Current Limitations

- The book currently scans fixed arrays to find the best price. This is simple and deterministic, but a production-grade version should use price levels or an indexed ladder.
- Cancel is linear by order ID. A future version should add a fixed-capacity order-ID index.
- The demo emits aggregate trade counts, not a downstream market-data feed.
- No persistence, recovery, networking, or FIX/OUCH protocol parser is included.

## Roadmap

1. Fixed-capacity price-level order book
2. Order-ID index for O(1) cancel/modify
3. Modify order support
4. Allocation guard tests for critical-path operations
5. Latency histogram benchmark with p50/p99/p99.9
6. Market-data event output
7. CI build and test workflow
