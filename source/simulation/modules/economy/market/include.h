#ifndef __MARKET_MODULE_INCLUDE_H
#define __MARKET_MODULE_INCLUDE_H

// Other-directory headers
#include "simulation/modules/economy/asset/asset_module.h"

// TEMP
#include "common/id.h" // using ID instead of agent_ID temporarily
using price_t = uint64;
using order_ID = ID;
using market_ID = ID;
using agent_ID = ID;
// TEMP

struct order {
    enum type { BUY, SELL };
    agent_ID agent = ID_NULL;
    price_t price = 0;
    uint64 quantity = 0;
};

struct order_match {
    asset_ID asset = ID_NULL;
    agent_ID buyer = ID_NULL;
    agent_ID seller = ID_NULL;
    price_t cost = 0;
    uint64 quantity = 0;
};

struct filled_order {
    agent_ID agent = ID_NULL;
    order_ID order = ID_NULL;
};

#endif
