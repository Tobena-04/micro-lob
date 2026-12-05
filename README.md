# MicroLOB — A Low-Latency Limit Order Book Engine

A C++17 limit order book matching engine with a multithreaded market data
simulator and a latency benchmark. Built to explore the data structures,
concurrency model, and performance characteristics of a real trading venue.

## Features

- **Price-time priority matching** for buy and sell orders.
- **Integer price representation** (`int64_t` ticks) to avoid floating-point error.
- **Multithreaded producer/consumer** market data pipeline
  (`ThreadSafeQueue` with `std::mutex` + `std::condition_variable`).
- **Benchmark harness** measuring throughput and average latency.
- **Order cancellation** and best-bid/best-ask query.

## Architecture

| Component | File | Responsibility |
|---|---|---|
| `Order`, `Trade` | `include/Order.hpp`, `include/Trade.hpp` | POD messages. |
| `OrderBook` | `include/OrderBook.hpp`, `src/OrderBook.cpp` | Matching engine (`std::map` of price levels, `std::deque` per level). |
| `ThreadSafeQueue` | `include/ThreadSafeQueue.hpp` | Producer/consumer handoff with clean shutdown. |
| `Simulator` | `include/Simulator.hpp`, `src/Simulator.cpp` | Random order flow around a mid-price. |
| `main` | `src/main.cpp` | Threading + timing. |

## Build & Run

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/micro_lob 1000000