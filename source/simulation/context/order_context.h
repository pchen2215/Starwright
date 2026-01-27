#ifndef __ORDER_CONTEXT_H
#define __ORDER_CONTEXT_H

// Higher-level headers
#include "common/data_structures/slot_map.h"
#include "statedata/order.h"

namespace ctx {

    struct order_book {
        using level_t = std::queue<uint32>;
        using ask_map = std::map<price_t, level_t, std::less<price_t>>;
        using bid_map = std::map<price_t, level_t, std::greater<price_t>>;

        uint32 currency;
        uint32 asset;
        ask_map asks;
        bid_map bids;
        std::vector<std::pair<uint32, sd::order::type>> queue;
    };

    class OrderStorage {
        friend class ctxproc;
    public:
        OrderStorage() = default;

    private:
        ds::slot_map<sd::order> _orders;
        ds::slot_map<order_book> _order_books;
    };

}

#endif
