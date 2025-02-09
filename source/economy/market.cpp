#include "agent.h"
#include "inventory.h"

// ================================================================================================
// CLASS MARKET DEFINITION

Market::Market(Location& location):
    m_location(location) { }

Market::Order* Market::bid(Agent& issuer,
                           asset_id_t asset_id,
                           c_amount price,
                           c_amount quantity,
                           Inventory& deliver_to) {
    Order* new_bid = new BuyOrder(*this, issuer, asset_id, price, quantity, deliver_to);
    // reserve space for items in destination inventory
    deliver_to.reserve(asset_id, quantity);
    return create_order(new_bid);
}
Market::Order* Market::ask(Agent& issuer,
                           asset_id_t asset_id,
                           c_amount price,
                           c_amount quantity,
                           Inventory& item_location) {
    Order* new_ask = new SellOrder(*this, issuer, asset_id, price, quantity, item_location);
    // freeze items in their current inventory
    item_location.freeze(asset_id, quantity);
    return create_order(new_ask);
}

void Market::remove_order(Order& order) {
    // load order book
    std::unordered_map<asset_id_t, std::map<c_amount, std::vector<Order*>>>* order_book;
    if (order.is_bid()) {
        order_book = &m_bids;
    } else order_book = &m_asks;
    // delete order
    std::map<c_amount, std::vector<Order*>>::iterator it
        = (*order_book)[order.m_asset_id].find(order.m_price);
    std::vector<Order*>& vec = it->second;
    if (vec.size() == 1) {
        (*order_book)[order.m_asset_id].erase(it);
    } else {
        vec[order.m_pos] = vec.back();
        vec[order.m_pos]->m_pos = order.m_pos;
        vec.pop_back();
    }
    delete& order;
}

Market::Order* Market::create_order(Order* new_order) {
    // load order book
    std::map<c_amount, std::vector<Order*>>* order_book;
    if (new_order->is_bid()) {
        order_book = &m_asks[new_order->m_asset_id];
    } else order_book = &m_bids[new_order->m_asset_id];
    // while the order book is not empty, go to the best price level in the order book
    while (!order_book->empty()) {
        // break if the best price in the order book is not sufficient to fulfill the new order
        if (new_order->is_bid()) {
            if (order_book->rbegin()->first > new_order->m_price) break;
        } else if (order_book->begin()->first < new_order->m_price) break;
        // distribute quantity of new order across the orders of the current price level
        std::vector<Order*>* price_level;
        if (new_order->is_bid()) {
            price_level = &order_book->begin()->second;
        } else price_level = &order_book->rbegin()->second;
        std::vector<c_amount> distribution(price_level->size());
        bool level_cleared = distribute(new_order->quantity(), *price_level, distribution);
        // fulfill the new order with the orders of the current price level
        for (size_t i = 0; i < price_level->size();) {
            fulfill_order(new_order, (*price_level)[i], distribution[i]);
            // if the order was completely filled, delete it from the order book
            if ((*price_level)[i]->is_complete()) {
                distribution[i] = distribution.back();
                distribution.pop_back();
                remove_order(*(*price_level)[i]);
                if (distribution.empty()) break;
            } else i++;
        }
        // if the price level was not completely cleared, the new order was completely filled
        if (!level_cleared) break;
    }
    // if the new order was completely filled, return nullptr
    if (new_order->is_complete()) {
        delete new_order;
        new_order = nullptr;
    // if the new order was not completely filled, add it to the order book
    } else {
        if (new_order->is_bid()) {
            new_order->m_pos = m_bids[new_order->m_asset_id][new_order->m_price].size();
            m_bids[new_order->m_asset_id][new_order->m_price].push_back(new_order);
        } else {
            new_order->m_pos = m_asks[new_order->m_asset_id][new_order->m_price].size();
            m_asks[new_order->m_asset_id][new_order->m_price].push_back(new_order);
        }
    }
    return new_order;
}
void Market::fulfill_order(Order* bid, Order* ask, c_amount quantity) {
    if (bid->is_ask()) std::swap(bid, ask);
    // remove items from seller inventory
    ask->m_inventory->unfreeze(ask->m_asset_id, quantity);
    ask->m_inventory->remove(ask->m_asset_id, quantity);
    ask->m_quantity -= quantity;
    // add items to buyer inventory
    bid->m_inventory->add(bid->m_asset_id, quantity);
    bid->m_quantity -= quantity;
    // TODO: transfer money from buyer to seller
}

bool Market::distribute(c_amount desired,
                        const std::vector<Order*>& orders,
                        std::vector<c_amount>& distribution) const {
    bool orders_cleared = false;
    c_amount total_offered = 0;
    for (size_t i = 0; i < orders.size(); i++) {
        total_offered += orders[i]->quantity();
        distribution[i] = orders[i]->quantity();
    }
    if (total_offered > desired) {
        for (size_t i = 0; i < orders.size(); i++) {
            float weight = (float)orders[i]->quantity() / total_offered;
            distribution[i] = (c_amount)std::ceil(desired * weight);
            total_offered -= orders[i]->quantity();
            desired -= distribution[i];
        }
    } else orders_cleared = true;
    return orders_cleared;
}

// ================================================================================================

void Market::print_market_state(asset_id_t asset_id) const {
    std::cout << "========== MARKET ==========\n";
    std::map<c_amount, std::vector<Order*>>::const_reverse_iterator it
        = m_asks.at(asset_id).crbegin();
    c_amount items_offered = 0;
    while (it != m_asks.at(asset_id).crend()) {
        std::cout << "  SELL " << asset_id;
        for (unsigned int i = 0; i < it->second.size(); i++) {
            items_offered += it->second[i]->quantity();
        }
        std::cout << " x" << items_offered;
        std::cout << " @ $" << (float)it->first / 100 << "\n";
        it++;
    }
    it = m_bids.at(asset_id).crbegin();
    items_offered = 0;
    while (it != m_bids.at(asset_id).crend()) {
        std::cout << "  BUY " << asset_id;
        for (unsigned int i = 0; i < it->second.size(); i++) {
            items_offered += it->second[i]->quantity();
        }
        std::cout << " x" << items_offered;
        std::cout << " @ $" << (float)it->first / 100 << "\n";
        it++;
    }
    std::cout << "============================\n";
}

// ================================================================================================
// CLASS ORDER DEFINITION

Market::Order::Order(const Market& market,
                     Agent& issuer,
                     asset_id_t asset_id,
                     c_amount price,
                     c_amount quantity,
                     Inventory& inventory):
    m_market(market), m_issuer(issuer), m_asset_id(asset_id),
    m_price(price), m_quantity(quantity), m_inventory(&inventory) { }
Market::BuyOrder::BuyOrder(const Market& market,
                           Agent& issuer,
                           asset_id_t asset_id,
                           c_amount price,
                           c_amount quantity,
                           Inventory& deliver_to):
    Order(market, issuer, asset_id, price, quantity, deliver_to) { }
Market::SellOrder::SellOrder(const Market& market,
                             Agent& issuer,
                             asset_id_t asset_id,
                             c_amount price,
                             c_amount quantity,
                             Inventory& item_location):
    Order(market, issuer, asset_id, price, quantity, item_location) { }

Market::Order::~Order() {
    m_issuer.remove_order(*this);
}
Market::BuyOrder::~BuyOrder() {
    if (!is_complete()) m_inventory->unreserve(m_asset_id, m_quantity);
}
Market::SellOrder::~SellOrder() {
    if (!is_complete()) m_inventory->unfreeze(m_asset_id, m_quantity);
}

asset_id_t Market::Order::asset_id() const {
    return m_asset_id;
}
c_amount Market::Order::quantity() const {
    return m_quantity;
}
c_amount Market::Order::price() const {
    return m_price;
}
Inventory& Market::Order::inventory() {
    return *m_inventory;
}
const Inventory& Market::Order::inventory() const {
    return *m_inventory;
}

bool Market::Order::is_bid() const {
    return false;
}
bool Market::BuyOrder::is_bid() const {
    return true;
}

bool Market::Order::is_ask() const {
    return false;
}
bool Market::SellOrder::is_ask() const {
    return true;
}

bool Market::Order::is_complete() const {
    return m_quantity == 0;
}

void Market::BuyOrder::set_destination(Inventory* new_destination) {
    m_inventory->unreserve(m_asset_id, m_quantity);
    m_inventory = new_destination;
    m_inventory->reserve(m_asset_id, m_quantity);
}

// ================================================================================================
