#include "agent.h"
#include "market.h"
// #include "facility.h"
#include "inventory.h"
#include <iostream>

Agent::Agent() { 
	personal_inventory_.set_max_capacity(PERSONAL_INVENTORY_CAPACITY); 
	owned_inventories_.insert(&personal_inventory_);
}

const std::string& Agent::name() const { return name_; }
void Agent::set_name(const std::string& new_name) { name_ = new_name; }

Inventory& Agent::personal_inventory() { return personal_inventory_; }
const Inventory& Agent::personal_inventory() const { return personal_inventory_; }
/*
bool Agent::owns(Facility& facility) const { return owned_facilities_.find(&facility) != owned_facilities_.end(); }
void Agent::add_facility(Facility& new_facility) {
	owned_facilities_.insert(&new_facility);
	if (new_facility.owner() != this) new_facility.set_owner(this);
}
void Agent::remove_facility(Facility& facility) {
	owned_facilities_.erase(&facility);
	if (facility.owner() == this) facility.set_owner(nullptr);
}
*/
bool Agent::owns(Inventory& inventory) const { return owned_inventories_.find(&inventory) != owned_inventories_.end(); }
void Agent::add_inventory(Inventory& new_inventory) { owned_inventories_.insert(&new_inventory); }
void Agent::remove_inventory(Inventory& inventory) { owned_inventories_.erase(&inventory); }

bool Agent::owns(Market::Order& order) const { return issued_orders_.find(&order) != issued_orders_.end(); }
void Agent::add_order(Market::Order& new_order) { issued_orders_.insert(&new_order); }
void Agent::remove_order(Market::Order& order) { issued_orders_.erase(&order); }

void Agent::print_assets() const {
	std::cout << "==== " << name_ << " ASSETS ====\n";
	std::cout << "  grain x" << owned_assets_of_type(1) 
		<< " / " << total_capacity() << "\n";
	std::cout << "  vegetables x" << owned_assets_of_type(2) 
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

c_amount Agent::owned_assets_of_type(asset_id_t id) const {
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