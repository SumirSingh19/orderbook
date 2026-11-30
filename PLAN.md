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
- **Order types:** limit only, or market orders too? →
- **Matching rule — price crossing (Case A):** what happens when a buy price is at or
  above the best ask, and where does the unfilled quantity go? →
- **Matching rule — priority at the same price (Case B):** whose order fills first? →
- **Cancel support:** →
- **Input format:** →
- **Output:** →
- **Out of scope for v1:** threads, networking, custom memory management, …
- **Definition of done:** →

## Open Questions
- Should any part of the engine be distributed? What would that cost in latency?

## v6+ — Advanced (optional, if time permits)
- Kernel-bypass networking (AF_XDP) to eliminate syscall overhead
- Binary exchange protocol (ITCH/OUCH-style) instead of text parsing
- Multicast market data feed with sequence-gap detection and recovery
- SIMD, NUMA awareness, nanosecond-level timing
- Deterministic replay: a recorded order stream always produces identical output
- Pre-trade risk checks

## Ideas for Later
- Bots with ML/AI-driven strategies
- Live visualization of the order book