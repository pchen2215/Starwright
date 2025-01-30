#include "agent.h"
#include "market.h"
#include "inventory.h"

Agent::Agent() { 
	personal_inventory_.set_max_capacity(PERSONAL_INVENTORY_CAPACITY); 
	owned_inventories_.insert(&personal_inventory_);
}

bool Agent::owns(Inventory& inventory) const { return owned_inventories_.contains(&inventory); }
void Agent::add_inventory(Inventory& new_inventory) { owned_inventories_.insert(&new_inventory); }
void Agent::remove_inventory(Inventory& inventory) { owned_inventories_.erase(&inventory); }

bool Agent::owns(Market::Order& order) const { return issued_orders_.contains(&order); }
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
	for (Market::Order* order: issued_orders_) {
		if (order->is_bid()) {
			std::cout << "  BUY ";
		} else std::cout << "  SELL ";
		std::cout << order->asset_id() << " x" << order->quantity()
			<< " @ $" << order->price() / 100.0 << "\n";
	}
}

c_amount Agent::owned_assets_of_type(asset_id_t id) const {
	c_amount amount = 0;
	for (Inventory* inv: owned_inventories_) {
		if (inv->contains(id)) amount += (*inv)[id].quantity();
	}
	return amount;
}

c_amount Agent::total_capacity() const {
	c_amount amount = 0;
	for (Inventory* inv: owned_inventories_) {
		amount += inv->max_capacity();
	}
	return amount;
}
