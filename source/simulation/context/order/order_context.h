#ifndef __ORDER_CONTEXT_H
#define __ORDER_CONTEXT_H

// Lower-level headers
#include "order_book.h"

// Higher-level headers
#include "common/data_structures/slot_map.h"
#include "simulation/components/order_component.h"

class OrderContext {
    friend class ctxproc;
public:
    OrderContext() = default;

private:
    ds::slot_map<cmp::order> _orders;
    ds::slot_map<order_book> _order_books;
};

#endif
