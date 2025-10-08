#ifndef __ID_H
#define __ID_H

using ID = uint32;
static constexpr ID ID_NULL = -1;

// ID subtypes
using agent_ID = ID;
using asset_ID = ID;
using inventory_ID = ID;
using market_ID = ID;
using move_ID = ID;
using order_ID = ID;

#endif
