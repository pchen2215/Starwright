#include "order_market_module.h"

void OrderMarketModule::initialize() {
    /// TODO:
    /// Implement market system init
    /// (if init is even necessary)
    /// (MarketModule is little more than a container after all)
}

order_market_ID OrderMarketModule::create_market() { return _markets.insert(); }
void OrderMarketModule::destroy_market(order_market_ID id) { _markets.erase(id); }
OrderMarket& OrderMarketModule::get_market(order_market_ID id) { return _markets[id]; }
const OrderMarket& OrderMarketModule::get_market(order_market_ID id) const { return _markets[id]; }
