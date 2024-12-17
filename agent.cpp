#include "agent.h"
#include "inventory.h"
#include <iostream>

const std::string& Agent::name() const { return name_; }

void Agent::set_name(const std::string& new_name) { name_ = new_name; }

void Agent::add_inventory(Inventory* new_inventory) { inventories_.insert(new_inventory); new_inventory->set_owner(this); }
void Agent::remove_inventory(Inventory* inventory) { inventories_.erase(inventory); inventory->set_owner(nullptr); }

void Agent::print_assets() const {
	std::cout << "==== " << name_ << " ASSETS ====\n";
	for (unsigned int i = 0; i < NUM_ASSET_TYPES; i++) {
		std::cout << "  item " << i << " x" << owned_assets_of_type(i) << "\n";
	}
}

c_amount Agent::owned_assets_of_type(unsigned int asset_id) const {
	c_amount amount = 0;
	std::unordered_set<Inventory*>::const_iterator it = inventories_.cbegin();
	while (it != inventories_.cend()) {
		amount += (*it)->num_items_of_type(asset_id);
		it++;
	}
	return amount;
}