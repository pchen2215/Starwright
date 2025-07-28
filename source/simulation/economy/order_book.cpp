#include "order_book.h"
#include "market.h"

OrderBook::idx_t OrderBook::ask(market_order ask) {
    // Repeatedly check best bid price for matches
    while (!_bids.empty() && _bids.begin()->first >= ask.price) {
        Level& level = _bids.begin()->second;

        // Match orders on level until level or order has been completely filled
        while (!level.empty()) {
            idx_t bid_idx = level.front();
            market_order& bid = _orders[bid_idx];
            uint64 amount = std::min(ask.quantity, bid.quantity);
            ask.quantity -= amount;
            bid.quantity -= amount;

            // TODO
            // at this point the order book should store a message that the orders were
            // matched so the market/economy system knows to execute necessary ownership
            // transfers
            // TODO
            
            // Remove current bid if it was completely filled
            if (bid.quantity == 0) {
                level.pop_front();
                _orders.erase(bid_idx);
            }

            // Check if ask has been filled completely
            if (ask.quantity == 0) {
                if (level.empty()) { _bids.erase(_bids.begin()); }
                return null;
            }
        }
        _bids.erase(_bids.begin());
    }

    // Store order if not filled completely
    idx_t idx = _orders.insert(ask);
    _asks[ask.price].push_back(idx);
    return idx;
}

OrderBook::idx_t OrderBook::bid(market_order bid) {
    // Repeatedly check best ask price for matches
    while (!_asks.empty() && _asks.begin()->first <= bid.price) {
        Level& level = _asks.begin()->second;

        // Match orders on level until level or order has been completely filled
        while (!level.empty()) {
            idx_t ask_idx = level.front();
            market_order& ask = _orders[ask_idx];
            uint64 amount = std::min(ask.quantity, bid.quantity);
            ask.quantity -= amount;
            bid.quantity -= amount;

            // TODO
            // at this point the order book should store a message that the orders were
            // matched so the market/economy system knows to execute necessary ownership
            // transfers
            // TODO

            // Remove current ask if it was completely filled
            if (ask.quantity == 0) {
                level.pop_front();
                _orders.erase(ask_idx);
            }

            // Check if bid has been filled completely
            if (bid.quantity == 0) {
                if (level.empty()) { _asks.erase(_asks.begin()); }
                return null;
            }
        }
        _asks.erase(_asks.begin());
    }

    // Store order if not filled completely
    idx_t idx = _orders.insert(bid);
    _bids[bid.price].push_back(idx);
    return idx;
}

void OrderBook::remove_ask(idx_t idx) {
    // Erase from sorted map
    Level& level = _asks[_orders[idx].price];
    for (auto it = level.begin(); it != level.end(); it++) if (*it == idx) {
        level.erase(it);
        if (level.empty()) { _asks.erase(_orders[idx].price); }
        break;
    }

    // Erase from order vector
    _orders.erase(idx);
}

void OrderBook::remove_bid(idx_t idx) {
    // Erase from sorted map
    Level& level = _bids[_orders[idx].price];
    for (auto it = level.begin(); it != level.end(); it++) if (*it == idx) {
        level.erase(it);
        if (level.empty()) { _asks.erase(_orders[idx].price); }
        break;
    }

    // Erase from order vector
    _orders.erase(idx);
}
