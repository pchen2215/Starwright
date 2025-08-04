#ifndef __ORDER_MARKET_MODULE_INCLUDE_H
#define __ORDER_MARKET_MODULE_INCLUDE_H

// Other-directory headers
#include "common/id.h"
#include "simulation/modules/economy/agent/agent_module.h"
#include "simulation/modules/economy/asset/asset_module.h"

// TEMP
using price_t = uint64;
// TEMP

using order_market_ID = ID;
using order_ID = ID;

enum order_type { BUY, SELL };

struct order {
    agent_ID agent = id::null;
    price_t price = 0;
    uint64 quantity = 0;
};

struct order_match {
    asset_ID asset = id::null;
    agent_ID buyer = id::null;
    agent_ID seller = id::null;
    price_t cost = 0;
    uint64 quantity = 0;
};

struct filled_order {
    agent_ID agent = id::null;
    order_ID order = id::null;
};

#endif
