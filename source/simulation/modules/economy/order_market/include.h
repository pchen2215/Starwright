#ifndef __ORDER_MARKET_MODULE_INCLUDE_H
#define __ORDER_MARKET_MODULE_INCLUDE_H

// Other-directory headers
#include "common/id.h"
#include "simulation/modules/economy/agent/agent_module.h"
#include "simulation/modules/economy/asset/asset_module.h"

// TEMP
using price_t = uint64;
// TEMP

using marketID = ID;
using orderID = ID;

enum order_type { BUY, SELL };

struct order {
    agentID agent = id::null;
    price_t price = 0;
    uint64 quantity = 0;
};

struct order_match {
    assetID asset = id::null;
    agentID buyer = id::null;
    agentID seller = id::null;
    price_t cost = 0;
    uint64 quantity = 0;
};

struct filled_order {
    agentID agent = id::null;
    orderID order = id::null;
};

#endif
