#ifndef __ORDER_CONTEXT_H
#define __ORDER_CONTEXT_H

// Higher-level headers
#include "common/data_structures/slot_map.h"
#include "statedata/order.h"

namespace ctx {

    struct order_book {
        using level_t = std::queue<id_t>;
        using ask_map = std::map<price_t, level_t, std::less<price_t>>;
        using bid_map = std::map<price_t, level_t, std::greater<price_t>>;

        id_t currency;
        id_t asset;
        ask_map asks;
        bid_map bids;
        std::vector<std::pair<id_t, sd::order::type>> queue;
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
