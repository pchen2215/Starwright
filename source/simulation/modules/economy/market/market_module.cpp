#include "market_module.h"

void MarketModule::initialize() {
    /// TODO:
    /// Implement market system init
    /// (if init is even necessary)
    /// (MarketModule is little more than a container after all)
}

marketID MarketModule::create_market() { return _markets.insert(); }
Market& MarketModule::get_market(marketID id) { return _markets[id]; }
const Market& MarketModule::get_market(marketID id) const { return _markets[id]; }
