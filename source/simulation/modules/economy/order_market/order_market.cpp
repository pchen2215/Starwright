#include "order_market.h"

std::vector<order_match> OrderMarket::get_matches() { return std::exchange(_matches, { }); }
std::vector<filled_order> OrderMarket::get_filled() { return std::exchange(_filled, { }); }

orderID OrderMarket::add_order(assetID asset, order_type type, const order& order) {
    assert(_order_books.contains(asset));
    orderID id = _order_info_map.next();
    OrderBook& book = _order_books.at(asset);
    OrderBook::idx_t idx = OrderBook::null;

    // Add order to book
    size_t i = _filled.size();
    if (type == order_type::BUY) {
        idx = book.bid(id, order, _matches, _filled);
    } else idx = book.ask(id, order, _matches, _filled);

    // Clean up filled orders
    for (; i < _filled.size(); i++) { _order_info_map.erase(_filled[i].order); }

    // Return new order if not completely filled
    if (idx == OrderBook::null) { return id::null; }
    return _order_info_map.insert({ asset, idx });
}

orderID OrderMarket::add_order(assetID asset, order_type type,
                               agentID agent, price_t price, uint64 quantity) {
    return add_order(asset, type, { agent, price, quantity });
}

const order& OrderMarket::get_order(orderID id) const {
    const order_info& info = _order_info_map[id];
    return _order_books.at(info.asset)[info.idx];
}

void OrderMarket::remove_order(orderID id) {
    const order_info& info = _order_info_map[id];
    _order_books.at(info.asset).remove(info.idx);
    _order_info_map.erase(id);
}

void OrderMarket::add_asset(assetID id) { _order_books.emplace(id, id); }
