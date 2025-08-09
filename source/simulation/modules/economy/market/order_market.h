#ifndef __ORDER_MARKET_H
#define __ORDER_MARKET_H

// Same-directory headers
#include "include.h"
#include "order_book.h"

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "simulation/modules/economy/agent/agent_module.h"
#include "simulation/modules/economy/asset/asset_module.h"

class OrderMarket {
public:
    OrderMarket() = default;

    /// <summary>
    /// Retrieves a list of order matches that have been made by the market
    /// since this function was last called.
    /// </summary>
    /// <returns>A vector containing all matchmaking results since the last
    /// time this function was called.</returns>
    std::vector<order_match> get_matches();

    /// <summary>
    /// Retrieves a list of orders that have been completely filled since this
    /// function was last called.
    /// </summary>
    /// <returns>A vector containing agent ID-order ID pairs representing orders
    /// that were completely filled in this order market since the last time
    /// this function was called.</returns>
    std::vector<filled_order> get_filled();

    /// <summary>
    /// Adds an order to the market.
    /// </summary>
    /// <param name="asset">The asset to order for.</param>
    /// <param name="type">Whether the order is to buy or sell.</param>
    /// <param name="order">The order.</param>
    /// <returns>The ID of the order, or id::null if it was filled
    /// immediately.</returns>
    order_ID add_order(asset_ID asset, order_type type, const order& order);
    
    /// <summary>
    /// Adds an order to the market.
    /// </summary>
    /// <param name="asset">The asset to order for.</param>
    /// <param name="type">Whether the order is to buy or sell.</param>
    /// <param name="agent">The ID of the agent making the order.</param>
    /// <param name="price">The price point of the order.</param>
    /// <param name="quantity">The quantity of the order.</param>
    /// <returns>The ID of the order, or id::null if it was filled
    /// immediately.</returns>
    order_ID add_order(asset_ID asset, order_type type,
                       agent_ID agent, price_t price, uint64 quantity);

    /// <summary>
    /// Retrieves an order from the market.
    /// </summary>
    /// <param name="id">The ID of the order.</param>
    /// <returns>The order.</returns>
    const order& get_order(order_ID id) const;

    /// <summary>
    /// Removes an order from the market.
    /// </summary>
    /// <param name="id">The ID of the order.</param>
    void remove_order(order_ID id);

    /// <summary>
    /// Adds an asset to the market. Must be called before the market can
    /// operate with orders of that asset.
    /// </summary>
    /// <param name="id">The asset ID.</param>
    void add_asset(asset_ID id);

private:
    // Orders
    struct order_info { asset_ID asset; OrderBook::idx_t idx; };
	ds::index_map<order_ID, order_info> _order_info_map;

    // Matchmaking
    std::unordered_map<asset_ID, OrderBook> _order_books;
    std::vector<order_match> _matches;
    std::vector<filled_order> _filled;
};

#endif
