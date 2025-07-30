#ifndef __MARKET_MODULE_INCLUDE_H
#define __MARKET_MODULE_INCLUDE_H

// Other-directory headers
#include "common/id.h"
#include "simulation/modules/economy/agent/agent_module.h"

// TEMP
using price = uint64;
// TEMP

using marketID = ID;
using orderID = ID;

enum order_type { BUY, SELL };
struct market_order {
    agentID agent = id::null;
    price price = 0;
    uint64 quantity = 0;
};

#endif
