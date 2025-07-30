#ifndef __MARKET_MODULE_H
#define __MARKET_MODULE_H

// Same-directory headers
#include "include.h"
#include "market.h"

// Other-directory headers
#include "common/data_structures/index_map.h"

class MarketModule {
public:
    MarketModule() = default;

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
    Market& get_market(marketID id);

    /// <summary>
    /// Retrieves a market from the market system.
    /// </summary>
    /// <param name="id">The market ID of the market to retrieve.</param>
    /// <returns>The market.</returns>
    const Market& get_market(marketID id) const;

private:
    ds::index_map<marketID, Market> _markets;
};

#endif
