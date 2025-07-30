#ifndef __ORDER_BOOK_H
#define __ORDER_BOOK_H

// Same-directory headers
#include "include.h"

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "common/data_structures/list.h"

class OrderBook {
public:
    using idx_t = uint64;
    static const idx_t null = -1;

    // Construction
    OrderBook() = delete;
    OrderBook(assetID asset);

    /// <summary>
    /// Posts a sell offer to the order book.
    /// </summary>
    /// <param name="id">The ID of the order.</param>
    /// <param name="ask">The ask offer.</param>
    /// <param name="matches">A vector to store order matches in.</param>
    /// <returns>The index of the order in the book, or idx_t::null if the
    /// order was completely filled immediately.</returns>
    idx_t ask(orderID id, order ask, std::vector<match>& matches);

    /// <summary>
    /// Posts a buy offer to the order book.
    /// </summary>
    /// <param name="id">The ID of the order.</param>
    /// <param name="bid">The bid offer.</param>
    /// <param name="matches">A vector to store order matches in.</param>
    /// <returns>The index of the order in the book, or idx_t::null if the
    /// order was completely filled immediately.</returns>
    idx_t bid(orderID id, order bid, std::vector<match>& matches);

    /// <summary>
    /// Removes an order from the book.
    /// </summary>
    /// <param name="idx">The index of the order.</param>
    void remove(idx_t idx);

    /// <summary>
    /// Retrieves a list of all orders that have been filled since this
    /// function was last called. The list will only contain orders that
    /// were completely filled; i.e. those whose remaining order quantity
    /// is zero.
    /// </summary>
    /// <returns>A vector containing the orderID of all orders that have
    /// been completely filled.</returns>
    std::vector<orderID> get_filled();

    // TEMP
    void print() const {
        auto it = _asks.rbegin();
        while (it != _asks.rend()) {
            uint64 sum = 0;
            for (idx_t idx: it->second) { sum += _orders[idx].data.quantity; }
            std::cout << "SELL PEW x" << sum << " @ " << it->first << "\n";
            it++;
        }
        for (const auto& level: _bids) {
            uint64 sum = 0;
            for (idx_t idx: level.second) { sum += _orders[idx].data.quantity; }
            std::cout << "BUY PEW x" << sum << " @ " << level.first << "\n";

        }
    }
    // TEMP

    // Subscript operator
    order& operator[](idx_t idx);
    const order& operator[](idx_t idx) const;

private:
    const assetID _asset;

    // Order sorting
    using Level = ds::list<idx_t>;
    std::map<price_t, Level, std::less<price_t>> _asks;
    std::map<price_t, Level, std::greater<price_t>> _bids;

    // Order data
    struct order_data { orderID id = id::null; order data; };
    ds::index_map<idx_t, order_data> _orders;
    std::vector<orderID> _filled;
};

#endif
