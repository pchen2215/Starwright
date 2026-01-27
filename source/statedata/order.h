#ifndef __STATEDATA_ORDER_H
#define __STATEDATA_ORDER_H

// TEMP
using price_t = uint64;
// TEMP

namespace sd {

    /// <summary>
    /// sd::order holds basic data about individual market orders that can be
    /// used to match buy and sell orders in the same order book and produce
    /// appropriate item move requests.
    /// </summary>
    struct order {
        enum class type: bool { BUY, SELL };
        uint32 agent = ID_NULL;
        uint32 inventory = ID_NULL;
        price_t price = 0;
        uint64 quantity = 0;
    };

}


#endif
