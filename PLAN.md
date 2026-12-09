# Mini Exchange in C++ — Order Book & Matching Engine

## Vision
A mini exchange built from scratch in C++: an order book and matching engine, with
trading bots on top and, later, clients sending orders over the network.

The goal is to understand C++ and low-latency systems in depth, and to justify every
design decision with benchmark numbers. Target audience: C++ developer interviews at
HFT/quant firms and product companies.

## Principles
- Build in layers: every version must run end-to-end.
- After every version, measure latency and throughput, and record the reasoning
  behind each decision in `docs/decisions.md`.
- Code first; study a concept when the code needs it. Course chapters continue
  separately, one lesson a day, in order.

## Roadmap

| Version | What it adds | Concepts covered |
|---|---|---|
| v1 | Single-threaded order book and matching engine, with tests | Core C++, STL |
| v2 | Remove allocations from the hot path; memory pool and custom containers | Memory management, move semantics |
| v3 | Bots/clients on separate threads alongside the engine | Concurrency: producer-consumer, thread pools, watchdog |
| v4 | Lock-free communication between threads | Atomics, SPSC ring buffer, false sharing, core pinning |
| v5 | Networking: clients submit orders, engine publishes a market data feed | Sockets, TCP/UDP, epoll — a complete exchange simulator |

Every version: benchmarks (p50 / p99 / p99.9 latency, throughput) and profiling with `perf`.

## v1 Scope  *(to be decided)*
- **Order types:** limit and market, both in v1.
  - **Limit:** buy/sell at the given price or better.
  - **Market:** fills against the best available prices. Any unfilled quantity rests
    in the book as a limit order at the price of its last fill ("market-to-limit").
    Reason: the trader wanted the full quantity, so the remainder keeps waiting for
    a deal instead of being cancelled.
  - If a market order gets **no fill at all** (opposite side empty), it is rejected
    and never enters the book. Reason: a resting order with no price could be
    exploited (e.g. matched against a SELL @ ₹10,000).
- **Matching rule — price crossing (Case A):** an incoming order matches when its
  price crosses the best opposite price (buy ≥ best ask, sell ≤ best bid). The trade
  happens at the **resting order's price**. It keeps matching level by level while
  prices still cross; any unfilled quantity rests in the book at its own limit price.
- **Matching rule — priority at the same price (Case B):** price-time priority (FIFO).
  Best price first; at the same price, the order that arrived first fills first.
- **Cancel support:** yes, in v1. Every order gets a unique order ID; cancel removes
  the order (or its unfilled remainder) by that ID alone. Reason: real traders cancel
  very often, and in v2 "find and remove an order" becomes a hot-path operation.
- **Input format:** a CSV text file, one message per line, processed top to bottom.
  - Field order: `msgType,orderId,side,orderType,price,qty`
  - `msgType`: `N` = new order, `C` = cancel. `side`: `B` / `S`. `orderType`: `L` / `M`.
  - Required fields per message:

    | Message | Required fields | Example |
    |---|---|---|
    | New limit | id, side, type, price, qty | `N,1,B,L,101.2,200` |
    | New market | id, side, type, qty (price left empty) | `N,2,S,M,,5` |
    | Cancel | id only | `C,1` |

  - `orderId` must be a positive integer (≥ 1). ID 0 is invalid.
  - `qty` must be > 0. For limit orders, `price` must be > 0. Zero or negative
    values make the order invalid.
  - Exact field count: `N` lines have 6 fields, `C` lines have 2. A market order
    still has the price field, left empty (`N,2,S,M,,5`).
  - A market order with a price (`N,2,S,M,100,5`) is rejected: the order is malformed.
  - No spaces around commas.
  - A line is rejected, and never reaches the order book, if it has the wrong
    field count, an unknown `msgType`, `side`, or `orderType`, or breaks any rule above.
  - No timestamp field: line order is arrival order, which gives time priority.
    Reason: v1 reads a single file sequentially, so a timestamp adds nothing.
  - Reason for CSV: readable, easy to write test cases by hand, and easy to
    record and replay. Binary formats come in v5/v6.
- **Output:** →
- **Out of scope for v1:** threads, networking, custom memory management, …
- **Definition of done:** →

## Open Questions
- Should any part of the engine be distributed? What would that cost in latency?
- (Before v2) How will I prove v2 produces exactly the same trades as v1?
- (Before v2) For a fair v1-vs-v2 benchmark, both need the same input. When does
  deterministic replay become necessary?

## v6+ — Advanced (optional, if time permits)
- Kernel-bypass networking (AF_XDP) to eliminate syscall overhead
- Binary exchange protocol (ITCH/OUCH-style) instead of text parsing
- Multicast market data feed with sequence-gap detection and recovery
- SIMD, NUMA awareness, nanosecond-level timing
- Deterministic replay: a recorded order stream always produces identical output
- Pre-trade risk checks

## Known Limitations (v1)
- Non-numeric values (e.g. `N,abc,B,L,100,10`) throw an exception from
  `stoi`/`stod` and stop the program. Fix later with proper error handling.

## Ideas for Later
- Bots with ML/AI-driven strategies
- Live visualization of the order book