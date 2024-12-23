#ifndef CORNUCOPIA_AGENT_H
#define CORNUCOPIA_AGENT_H

#include "defines.h"
#include "inventory.h"
#include "market.h"
#include <string>
#include <vector>
#include <unordered_set>

class Agent {
public:
	Agent();

	const std::string& name() const;

	void set_name(const std::string& new_name);

	void add_inventory(Inventory& new_inventory);
	void remove_inventory(Inventory& inventory);

	void add_order(Market::Order& new_order);
	void remove_order(Market::Order& order);

	// temp function
	void print_assets() const;
	void print_orders() const;
private:
	std::string name_;
	Inventory personal_inventory_;
	std::unordered_set<Inventory*> owned_inventories_;
	std::unordered_set<Market::Order*> issued_orders_;

	// temp functions
	c_amount owned_assets_of_type(const std::string& id) const;
	c_amount total_capacity() const;
};

#endif