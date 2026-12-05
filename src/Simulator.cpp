#include "Simulator.hpp"


Simulator::Simulator(uint64_t seed, int64_t mid_price, int64_t tick_range)
    : rng_(seed), mid_price_(mid_price), tick_range_(tick_range) {}

Order Simulator::nextOrder(uint64_t id) {
    std::uniform_int_distribution<int64_t> price_dist(mid_price_ - tick_range_,
                                                    mid_price_ + tick_range_);
    
    std::uniform_int_distribution<uint32_t> qty_dist(1, 100);
    std::uniform_int_distribution<int> side_dist(0, 1);

    Side side = side_dist(rng_) == 0 ? Side::Buy : Side::Sell;
    return Order(id, price_dist(rng_), qty_dist(rng_), side);
}