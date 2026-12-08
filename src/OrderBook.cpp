#include "OrderBook.hpp"
#include <algorithm>


std::vector<Trade> OrderBook::addOrder(Order order) {
    std::vector<Trade> trades;

    if (order.side == Side::Buy) {
        // Match against asks, cheapest ask first
        while (order.quantity > 0 && !asks_.empty()) {
            auto best_ask_it = asks_.begin();
            int64_t ask_price = best_ask_it->first;
            
            if (ask_price > order.price) break; // no cross, stop

            auto& level = best_ask_it->second;
            while (order.quantity > 0 && !level.empty()) {
                Order& resting = level.front();
                uint32_t fill_qty = std::min(order.quantity, resting.quantity);
                trades.push_back({order.id, resting.id, ask_price, fill_qty});
                order.quantity -= fill_qty;
                resting.quantity -= fill_qty;
                
                if (resting.quantity == 0) level.pop_front();
            }
            if (level.empty()) asks_.erase(best_ask_it);
        }
        if (order.quantity > 0) {
            bids_[order.price].push_back(order);
        }
    } else {
        // Match against bids, highest bid first.
        while (order.quantity > 0 && !bids_.empty()) {
            auto best_bid_it = bids_.begin();
            int64_t bid_price = best_bid_it->first;
            if (bid_price < order.price) break;

            auto& level = best_bid_it->second;
            while (order.quantity > 0 && !level.empty()) {
                Order& resting = level.front();
                uint32_t fill_qty = std::min(order.quantity, resting.quantity);
                trades.push_back({resting.id, order.id, bid_price, fill_qty});
                order.quantity -= fill_qty;
                resting.quantity -= fill_qty;
                if (resting.quantity == 0) level.pop_front();
            }
            if (level.empty()) bids_.erase(best_bid_it);
        }
        if (order.quantity > 0) {
            asks_[order.price].push_back(order);
        }
    }
    return trades;
}

bool OrderBook::cancelOrder(uint64_t id) {
    for (auto& pair : bids_) {
        auto& level = pair.second;
        for (auto it = level.begin(); it != level.end(); ++it) {
            if (it->id == id) { level.erase(it); return true; }
        }
    }
    return false;
}

bool OrderBook::bestBid(int64_t& price, uint32_t& qty) const {
    if (bids_.empty()) return false;
    auto it = bids_.begin();
    price = it->first;
    qty = 0;
    
    for (const auto& o : it->second) qty += o.quantity;
    return true;
}

bool OrderBook::bestAsk(int64_t& price, uint32_t& qty) const {
    if (asks_.empty()) return false;
    auto it = asks_.begin();
    price = it->first;
    qty = 0;

    for (const auto& o : it->second) qty += o.quantity;
    return true;
}