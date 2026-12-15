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
```

## Machine Specs

Run performed on Mac M2 Chip yielding the following results averaged over 10 runs:

| Metric | Result (Average) |
| --- | --- |
| Orders requested/processed | 1e+6 |
| Trades generated | 7.77233e+5 |
| Total time (ms) | 145.49e+2 |
| Thoroughput (o/s) | 6.87544e+06 |
| Avg latency (ns) | 145.49 |
| Bid levels | 30.00 |
| Ask levels | 30.00 |
| Best bid | 9983.00 x 110.00 |
| Best ask | 9986.00 x 31.00 |
| Spread | 3.00 |
