#include "market_module.h"

market_ID MarketModule::create_group() {
    _order_markets.emplace_back();
    return _group_info_map.insert((idx_t)_order_markets.size() - 1);
}

void MarketModule::destroy_group(market_ID id) {
    const group_info& group = _group_info_map[id];
    idx_t idx = null;

    // Destroy order market
    idx = group.order_market;
    std::swap(_order_markets[idx], _order_markets.back());
    _order_markets.pop_back();
    for (group_info& other: _group_info_map) if (other.order_market == _order_markets.size()) {
        other.order_market = idx;
        break;
    }

    // Erase market group
    _group_info_map.erase(id);
}

market_group MarketModule::get_group(market_ID id) {
    const group_info& group = _group_info_map[id];
    return { &_order_markets[group.order_market] };
}

const_market_group MarketModule::get_group(market_ID id) const {
    const group_info& group = _group_info_map[id];
    return { &_order_markets[group.order_market] };
}
