# MicroLOB

Project to learn about how modern financial work

A C++17 limit order book matching engine with a multithreaded market data simulator and latency benchmark.

## Build & Run

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/micro_lob 1000000