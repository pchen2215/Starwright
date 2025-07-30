#include "order_market.h"

orderID OrderMarket::add_order(assetID asset, order_type type, const order& order) {
    orderID id = _order_info_map.next();
    OrderBook& book = _order_books[asset];
    OrderBook::idx_t idx = type == order_type::BUY ? book.bid(id, order) : book.ask(id, order);
    if (idx == OrderBook::null) { return id::null; }
    return _order_info_map.insert({ asset, idx });
}

orderID OrderMarket::add_order(assetID asset, order_type type,
                          agentID agent, price price, uint64 quantity) {
    return add_order(asset, type, { agent, price, quantity });
}

const order& OrderMarket::get_order(orderID id) const {
    const order_info& info = _order_info_map[id];
    return _order_books.at(info.asset)[info.idx];
}

void OrderMarket::remove_order(orderID id) {
    const order_info& info = _order_info_map[id];
    _order_books[info.asset].remove(info.idx);
    _order_info_map.erase(id);
}
