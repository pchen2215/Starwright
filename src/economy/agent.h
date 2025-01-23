#ifndef AGENT_H
#define AGENT_H

#include "inventory.h"
#include "market.h"

class Facility;

class Agent {
public: // ========================================================================================
	Agent();

	inline const std::string& name() const				{ return name_; }
	inline void set_name(const std::string& new_name)	{ name_ = new_name; }

	inline Inventory& personal_inventory()				{ return personal_inventory_; }
	inline const Inventory& personal_inventory() const	{ return personal_inventory_; }

	bool owns(Inventory& inventory) const;
	void add_inventory(Inventory& new_inventory);
	void remove_inventory(Inventory& inventory);

	bool owns(Market::Order& order) const;
	void add_order(Market::Order& new_order);
	void remove_order(Market::Order& order);

	// temp function
	void print_assets() const;
	void print_orders() const;
private: // =======================================================================================
	std::string name_;
	Inventory personal_inventory_;
	std::unordered_set<Facility*> owned_facilities_;
	std::unordered_set<Inventory*> owned_inventories_;
	std::unordered_set<Market::Order*> issued_orders_;

	// temp functions
	c_amount owned_assets_of_type(asset_id_t id) const;
	c_amount total_capacity() const;
}; // =============================================================================================

#endif
