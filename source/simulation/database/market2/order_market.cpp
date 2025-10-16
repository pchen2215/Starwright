#include "order_market.h"

std::vector<order_match> OrderMarket::get_matches() { return std::exchange(_matches, { }); }
std::vector<filled_order> OrderMarket::get_filled() { return std::exchange(_filled, { }); }

order_ID OrderMarket::add_order(db::asset_ID asset, order::type type, const order& order) {
    assert(_order_books.contains(asset));
    order_ID id = _order_info_map.next();
    OrderBook& book = _order_books.at(asset);
    OrderBook::idx_t idx = OrderBook::null;

    // Add order to book
    size_t i = _filled.size();
    if (type == order::type::BUY) {
        idx = book.bid(id, order, _matches, _filled);
    } else idx = book.ask(id, order, _matches, _filled);

    // Clean up filled orders
    for (; i < _filled.size(); i++) { _order_info_map.erase(_filled[i].order); }

    // Return new order if not completely filled
    if (idx == OrderBook::null) { return ID_NULL; }
    return _order_info_map.insert(asset, idx);
}

order_ID OrderMarket::add_order(db::asset_ID asset, order::type type,
                                agent_ID agent, price_t price, uint64 quantity) {
    return add_order(asset, type, { agent, price, quantity });
}

const order& OrderMarket::get_order(order_ID id) const {
    const order_info& info = _order_info_map[id];
    return _order_books.at(info.asset)[info.idx];
}

void OrderMarket::remove_order(order_ID id) {
    const order_info& info = _order_info_map[id];
    _order_books.at(info.asset).remove(info.idx);
    _order_info_map.erase(id);
}

void OrderMarket::add_asset(db::asset_ID id) { _order_books.emplace(id, id); }
