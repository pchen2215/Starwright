#include "agent.h"
#include "market.h"
#include "inventory.h"

Agent::Agent(const std::string& name):
    m_name(name) {
    m_personal_inventory.set_max_capacity(PERSONAL_INVENTORY_CAPACITY);
    m_owned_inventories.insert(&m_personal_inventory);
}

const std::string& Agent::name() const {
    return m_name;
}

Inventory& Agent::personal_inventory() {
    return m_personal_inventory;
}
const Inventory& Agent::personal_inventory() const {
    return m_personal_inventory;
}

bool Agent::owns(Inventory& inventory) const {
    return m_owned_inventories.contains(&inventory);
}
void Agent::add_inventory(Inventory& new_inventory) {
    m_owned_inventories.insert(&new_inventory);
}
void Agent::remove_inventory(Inventory& inventory) {
    m_owned_inventories.erase(&inventory);
}

bool Agent::owns(Market::Order& order) const {
    return m_issued_orders.contains(&order);
}
void Agent::add_order(Market::Order& new_order) {
    m_issued_orders.insert(&new_order);
}
void Agent::remove_order(Market::Order& order) {
    m_issued_orders.erase(&order);
}

void Agent::print_assets() const {
    std::cout << "==== " << m_name << " ASSETS ====\n";
    std::cout << "  grain x" << owned_assets_of_type(1)
        << " / " << total_capacity() << "\n";
    std::cout << "  vegetables x" << owned_assets_of_type(2)
        << " / " << total_capacity() << "\n";
}
void Agent::print_orders() const {
    std::cout << "==== " << m_name << " ORDERS ====\n";
    for (Market::Order* order : m_issued_orders) {
        if (order->is_bid()) {
            std::cout << "  BUY ";
        } else std::cout << "  SELL ";
        std::cout << order->asset_id() << " x" << order->quantity()
            << " @ $" << order->price() / 100.0 << "\n";
    }
}

c_amount Agent::owned_assets_of_type(asset_id_t id) const {
    c_amount amount = 0;
    for (Inventory* inv : m_owned_inventories) {
        if (inv->contains(id)) amount += (*inv)[id].quantity();
    }
    return amount;
}
c_amount Agent::total_capacity() const {
    c_amount amount = 0;
    for (Inventory* inv : m_owned_inventories) {
        amount += inv->max_capacity();
    }
    return amount;
}
