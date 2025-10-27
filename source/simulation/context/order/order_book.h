#ifndef __ORDER_BOOK_H
#define __ORDER_BOOK_H

// Other-directory headers
#include "simulation/components/order_component.h"

struct order_book {
    using level_t = std::queue<id_t>;
    using ask_map = std::map<price_t, level_t, std::less<price_t>>;
    using bid_map = std::map<price_t, level_t, std::greater<price_t>>;

    id_t currency;
    id_t asset;
    ask_map asks;
    bid_map bids;
    std::vector<std::pair<id_t, cmp::order::type>> queue;
};

#endif
