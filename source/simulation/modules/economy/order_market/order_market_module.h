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
    /// Creates an order market.
    /// </summary>
    /// <returns>The ID of the new market.</returns>
    order_market_ID create_market();

    /// <summary>
    /// Destroys an order market.
    /// </summary>
    /// <param name="id">The ID of the market.</param>
    void destroy_market(order_market_ID id);

    /// <summary>
    /// Retrieves an order market from the module.
    /// </summary>
    /// <param name="id">The ID of the order market.</param>
    /// <returns>The market.</returns>
    OrderMarket& get_market(order_market_ID id);

    /// <summary>
    /// Retrieves an order market from the module.
    /// </summary>
    /// <param name="id">The ID of the order market.</param>
    /// <returns>The market.</returns>
    const OrderMarket& get_market(order_market_ID id) const;

private:
    ds::index_map<order_market_ID, OrderMarket> _markets;
};

#endif
