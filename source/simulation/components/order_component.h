#ifndef __ORDER_COMPONENT_H
#define __ORDER_COMPONENT_H

// TEMP
using price_t = uint64;
// TEMP

enum class order_type: bool { BUY, SELL };

/// <summary>
/// order_cmp holds basic data about individual market orders that can be used
/// to match buy and sell orders in the same order book and produce appropriate
/// item move requests.
/// </summary>
struct order_cmp {
    id_t agent = ID_NULL;
    id_t inventory = ID_NULL;
    price_t price = 0;
    uint64 quantity = 0;
};

#endif
