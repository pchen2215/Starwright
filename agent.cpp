#include "agent.h"
#include "market.h"
#include "inventory.h"
#include <iostream>

#define PERSONAL_INVENTORY_CAPACITY 100

Agent::Agent() { 
	personal_inventory_.set_max_capacity(PERSONAL_INVENTORY_CAPACITY); 
	owned_inventories_.insert(&personal_inventory_);
}

const std::string& Agent::name() const { return name_; }

void Agent::set_name(const std::string& new_name) { name_ = new_name; }

void Agent::add_inventory(Inventory& new_inventory) { owned_inventories_.insert(&new_inventory); }
void Agent::remove_inventory(Inventory& inventory) { owned_inventories_.erase(&inventory); }

void Agent::add_order(Market::Order& new_order) { issued_orders_.insert(&new_order); }
void Agent::remove_order(Market::Order& order) { issued_orders_.erase(&order); }

void Agent::print_assets() const {
	std::cout << "==== " << name_ << " ASSETS ====\n";
	std::cout << "  item 1 x" << owned_assets_of_type("item1") 
		<< " / " << total_capacity() << "\n";
	std::cout << "  item 2 x" << owned_assets_of_type("item2") 
		<< " / " << total_capacity() << "\n";
}

void Agent::print_orders() const {
	std::cout << "==== " << name_ << " ORDERS ====\n";
	std::unordered_set<Market::Order*>::const_iterator it = issued_orders_.cbegin();
	while (it != issued_orders_.cend()) {
		if ((*it)->is_bid()) std::cout << "  BUY ";
		else std::cout << "  SELL ";
		std::cout << (*it)->asset_id() << " x" << (*it)->quantity() 
			<< " @ $" << (*it)->price() / 100.0 << "\n";
		it++;
	}
}

c_amount Agent::owned_assets_of_type(const std::string& id) const {
	c_amount amount = 0;
	std::unordered_set<Inventory*>::const_iterator it = owned_inventories_.cbegin();
	while (it != owned_inventories_.cend()) {
		if ((*it)->contains(id)) amount += (*(*it))[id].quantity();
		it++;
	}
	return amount;
}

c_amount Agent::total_capacity() const {
	c_amount amount = 0;
	std::unordered_set<Inventory*>::const_iterator it = owned_inventories_.cbegin();
	while (it != owned_inventories_.cend()) {
		amount += (*it)->max_capacity();
		it++;
	}
	return amount;
}