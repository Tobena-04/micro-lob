#pragma once
#include <cstdint>

// object representing the a successful transaction that took place. it has the id
// of both the buy and sell orders that were matched with each other as well as the transaction
// details (price & quantity)
struct Trade {
    uint64_t buy_order_id;
    uint64_t sell_order_id;
    int64_t price;
    uint32_t quantity;
};