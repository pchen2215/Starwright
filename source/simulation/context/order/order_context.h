#ifndef __ORDER_CONTEXT_H
#define __ORDER_CONTEXT_H

// Same-directory headers
#include "order_book.h"

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "simulation/components/order_component.h"

class OrderContext { CONTEXT_MODULE;
public:
    OrderContext() = default;

private:
    ds::index_map<id_t, order_cmp> _orders;
    ds::index_map<id_t, order_book> _order_books;
};

#endif
