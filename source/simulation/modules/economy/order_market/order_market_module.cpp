#include "order_market_module.h"

void OrderMarketModule::initialize() {
    /// TODO:
    /// Implement market system init
    /// (if init is even necessary)
    /// (MarketModule is little more than a container after all)
}

marketID OrderMarketModule::create_market() { return _markets.insert(); }
OrderMarket& OrderMarketModule::get_market(marketID id) { return _markets[id]; }
const OrderMarket& OrderMarketModule::get_market(marketID id) const { return _markets[id]; }
