#include "order_book.h"
#include "order_market.h"

OrderBook::OrderBook(assetID asset): _asset(asset) { }

OrderBook::idx_t OrderBook::ask(orderID id, order ask, std::vector<order_match>& matches,
                                std::vector<filled_order>& filled) {
    // Repeatedly check best bid price for matches
    while (!_bids.empty() && _bids.begin()->first >= ask.price) {
        ds::flat_list<idx_t>& level = _bids.begin()->second;

        // Fill bids on the level until either the level or ask is completely filled
        while (!level.empty()) {
            idx_t bid_idx = level.front();
            order& bid = _orders[bid_idx].data;
            uint64 amount = std::min(ask.quantity, bid.quantity);
            ask.quantity -= amount;
            bid.quantity -= amount;

            // Record match
            matches.emplace_back(_asset, bid.agent, ask.agent, bid.price, amount);
            
            // Remove current bid if it was completely filled
            if (bid.quantity == 0) {
                level.pop_front();
                filled.emplace_back(bid.agent, _orders[bid_idx].id);
                _orders.erase(bid_idx);
                if (level.empty()) {
                    _bids.erase(_bids.begin());
                    break;
                }
            } else return null;

            // Check if ask has been filled completely
            if (ask.quantity == 0) { return null; }
        }
    }

    // Store order if not filled completely
    idx_t idx = _orders.insert({ id, ask });
    _asks[ask.price].push_back(idx);
    return idx;
}

OrderBook::idx_t OrderBook::bid(orderID id, order bid, std::vector<order_match>& matches,
                                std::vector<filled_order>& filled) {
    // Repeatedly check best ask price for matches
    while (!_asks.empty() && _asks.begin()->first <= bid.price) {
        ds::flat_list<idx_t>& level = _asks.begin()->second;

        // Fill asks on the level until either the level or bid is completely filled
        while (!level.empty()) {
            idx_t ask_idx = level.front();
            order& ask = _orders[ask_idx].data;
            uint64 amount = std::min(ask.quantity, bid.quantity);
            ask.quantity -= amount;
            bid.quantity -= amount;

            // Record match
            matches.emplace_back(_asset, bid.agent, ask.agent, ask.price, amount);
            
            // Remove current ask if it was completely filled
            if (ask.quantity == 0) {
                level.pop_front();
                filled.emplace_back(bid.agent, _orders[ask_idx].id);
                _orders.erase(ask_idx);
                if (level.empty()) {
                    _asks.erase(_asks.begin());
                    break;
                }
            } else return null;

            // Check if bid has been filled completely
            if (bid.quantity == 0) { return null; }
        }
    }

    // Store order if not filled completely
    idx_t idx = _orders.insert({ id, bid });
    _bids[bid.price].push_back(idx);
    return idx;
}

void OrderBook::remove(idx_t idx) {
    // Check if order is an ask or bid
    price_t price = _orders[idx].data.price;
    ds::flat_list<idx_t>& level = _asks.contains(price) ? _asks[price] : _bids[price];

    // Remove order from price level
    for (auto it = level.begin(); it != level.end(); it++) if (*it == idx) {
        level.erase(it);
        if (level.empty()) { _asks.erase(_orders[idx].data.price); }
        break;
    }

    // Erase from order vector
    _orders.erase(idx);
}

order& OrderBook::operator[](idx_t idx) { return _orders[idx].data; }
const order& OrderBook::operator[](idx_t idx) const { return _orders[idx].data; }
