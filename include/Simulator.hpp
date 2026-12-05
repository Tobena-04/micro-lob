#pragma once
#include "Order.hpp"
#include <random>
#include <cstdint>


class Simulator {
    public:
        explicit Simulator(uint64_t seed = 42,
                            int64_t mid_price_ = 10000,
                            int64_t tick_range_ = 50);
        
        Order nextOrder(uint64_t id);
    
    private:
            std::mt19937 rng_;
            int64_t mid_price_;
            int64_t tick_range_;
};