#ifndef __ORDER_MARKET_MODULE_H
#define __ORDER_MARKET_MODULE_H

// Same-directory headers
#include "include.h"
#include "order_market.h"

// Other-directory headers
#include "common/data_structures/index_map.h"

class OrderMarketModule {
public:
    OrderMarketModule() = default;

    /// <summary>
    /// Initializes the system.
    /// </summary>
    void initialize();

    /// <summary>
    /// Creates a new market.
    /// </summary>
    /// <returns>The market ID of the new market.</returns>
    marketID create_market();

    /// <summary>
    /// Retrieves a market from the market system.
    /// </summary>
    /// <param name="id">The market ID of the market to retrieve.</param>
    /// <returns>The market.</returns>
    OrderMarket& get_market(marketID id);

    /// <summary>
    /// Retrieves a market from the market system.
    /// </summary>
    /// <param name="id">The market ID of the market to retrieve.</param>
    /// <returns>The market.</returns>
    const OrderMarket& get_market(marketID id) const;

private:
    ds::index_map<marketID, OrderMarket> _markets;
};

#endif
