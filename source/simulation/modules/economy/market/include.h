#ifndef __MARKET_SYSTEM_INCLUDE_H
#define __MARKET_SYSTEM_INCLUDE_H

#include "common/id.h"

// TEMP
using price = uint64;
// TEMP

using marketID = ID;
using orderID = ID;

enum order_type { BUY, SELL };
struct market_order {
    price price = 0;
    uint64 quantity = 0;
};

#endif
