#pragma once
#include <cstdint>
#include <vector>

// Order object that represents order event (buy/sell), an id_number, price point and quantity

enum class Side : uint8_t { Buy, Sell };

struct Order {
    uint64_t id;
    int64_t price;
    uint32_t quantity;
    Side side;

    Order() = default;
    Order(uint64_t id_, int64_t price_, uint32_t qty_, Side side_)
        : id(id_), price(price_), quantity(qty_), side(side_) {}
};