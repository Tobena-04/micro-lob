#include "OrderBook.hpp"
#include "ThreadSafeQueue.hpp"
#include "Simulator.hpp"
#include <thread>
#include <iostream>
#include <chrono>
#include <atomic>
#include <cstdint>
#include <string>

int main(int argc, char** argv) {
    uint64_t NUM_ORDERS = 1'000'000;
    if (argc > 1) {
        NUM_ORDERS = std::stoull(argv[1]);
    }

    ThreadSafeQueue<Order> queue;
    OrderBook book;
    std::atomic<uint64_t> trades_count{0};
    std::atomic<uint64_t> processed{0};

    // Consumer: single thread that drains the queue and feeds the book.
    auto consumer = [&]() {
        Order order;
        while (queue.pop(order)) {
            auto trades = book.addOrder(order);
            trades_count.fetch_add(trades.size(), std::memory_order_relaxed);
            processed.fetch_add(1, std::memory_order_relaxed);
        }
    };

    auto start = std::chrono::high_resolution_clock::now();

    std::thread consumer_thread(consumer);

    // Producer: main thread generates orders.
    Simulator sim(/*seed=*/42, /*mid=*/10000, /*range=*/50);
    for (uint64_t i = 0; i < NUM_ORDERS; i++) {
        queue.push(sim.nextOrder(i));
    }
    queue.setDone();

    consumer_thread.join();

    auto end = std::chrono::high_resolution_clock::now();
    auto total_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

    double throughput = static_cast<double>(NUM_ORDERS) * 1e9 / total_ns;
    double avg_latency = static_cast<double>(total_ns) / NUM_ORDERS;

    std::cout << "=== MicroLOB Benchmark ===\n";
    std::cout << "Orders requested : " << NUM_ORDERS << "\n";
    std::cout << "Orders processed : " << processed.load() << "\n";
    std::cout << "Trades generated : " << trades_count.load() << "\n";
    std::cout << "Total time (ms)  : " << total_ns / 1e6 << "\n";
    std::cout << "Throughput (o/s) : " << throughput << "\n";
    std::cout << "Avg latency (ns) : " << avg_latency << "\n";
    std::cout << "Bid levels       : " << book.bidLevels() << "\n";
    std::cout << "Ask levels       : " << book.askLevels() << "\n";
    
    int64_t bid_p = 0, ask_p = 0;
    uint32_t bid_q = 0, ask_q = 0;
    if (book.bestBid(bid_p, bid_q) && book.bestAsk(ask_p, ask_q)) {
        std::cout << "Best bid         : " << bid_p << " x " << bid_q << "\n";
        std::cout << "Best ask         : " << ask_p << " x " << ask_q << "\n";
        std::cout << "Spread (ticks)   : " << (ask_p - bid_p) << "\n";
    }

    return 0;
}