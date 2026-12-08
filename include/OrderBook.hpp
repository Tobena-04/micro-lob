#pragma once
#include "Order.hpp"
#include "Trade.hpp"
#include <map>
#include <deque>
#include <vector>
#include <functional>
#include <cstdint>


class OrderBook {
    public:
        // Attempts to match `order` against resting liquidity.
        // Returns every fill that occurred. Any unfilled remainder is
        // inserted into the book (limit-order semantics)
        std::vector<Trade> addOrder(Order order);

        //Removes an order by id if it is still resting. Returns false if not found
        bool cancelOrder(uint64_t id);

        bool bestBid(int64_t& price, uint32_t& qty) const;
        bool bestAsk(int64_t& price, uint32_t& qty) const;

        size_t bidLevels() const { return bids_.size(); }
        size_t askLevels() const { return asks_.size(); }
    
    
    private:
        // Bids: highest price first (std::greater)
        std::map<int64_t, std::deque<Order>, std::greater<int64_t>> bids_;
        // Asks: lowest price first (default std::less)
        std::map<int64_t, std::deque<Order>> asks_;
};