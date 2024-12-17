#ifndef CORNUCOPIA_AGENT_H
#define CORNUCOPIA_AGENT_H

#include "defines.h"
#include <string>
#include <vector>
#include <unordered_set>

class Market;
class Order;
class Inventory;
class Agent {
public:
	const std::string& name() const;

	void set_name(const std::string& new_name);

	void add_inventory(Inventory* new_inventory);
	void remove_inventory(Inventory* inventory);

	// temp function
	void print_assets() const;
private:
	std::string name_;
	std::unordered_set<Inventory*> inventories_;

	// TODO
	// Associative container mapping Markets to orders in that market

	// temp function
	c_amount owned_assets_of_type(unsigned int asset_id) const;
};

#endif