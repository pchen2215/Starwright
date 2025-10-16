#ifndef __MARKET_DATABASE_H
#define __MARKET_DATABASE_H

// Same-directory headers
#include "include.h"
#include "order_market.h"

// Other-directory headers
#include "common/data_structures/index_map.h"

using market_group = std::tuple<OrderMarket*>;
using const_market_group = std::tuple<const OrderMarket*>;

class MarketDatabase {
    using idx_t = uint16;
    static constexpr idx_t null = -1;
public:
    MarketDatabase() = default;

    /// <summary>
    /// Creates a new market group. It will be initialized with an order market.
    /// </summary>
    /// <returns>The ID of the new group.</returns>
    market_ID create_group();

    /// <summary>
    /// Destroys a market group.
    /// </summary>
    /// <param name="id">The ID of the group.</param>
    void destroy_group(market_ID id);

    /// <summary>
    /// Retrieves a market group from the module.
    /// </summary>
    /// <param name="id">The ID of the group.</param>
    /// <returns>The market group.</returns>
    market_group get_group(market_ID id);

    /// <summary>
    /// Retrieves a market group from the module.
    /// </summary>
    /// <param name="id">The ID of the group.</param>
    /// <returns>The market group.</returns>
    const_market_group get_group(market_ID id) const;

private:
    // Group info
    struct group_info { idx_t order_market = null; };
    ds::index_map<market_ID, group_info> _group_info_map;

    // Markets
    std::vector<OrderMarket> _order_markets;
};

#endif
