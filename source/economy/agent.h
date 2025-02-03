#ifndef AGENT_H
#define AGENT_H

#include "inventory.h"
#include "market.h"

class Agent {
public: // ========================================================================================
	Agent();

	inline const std::string& name() const
		{ return m_name; }
	inline void set_name(const std::string& new_name)
		{ m_name = new_name; }

	inline Inventory& personal_inventory()
		{ return m_personal_inventory; }
	inline const Inventory& personal_inventory() const
		{ return m_personal_inventory; }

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
	std::string m_name;
	Inventory m_personal_inventory;
	std::unordered_set<Inventory*> m_owned_inventories;
	std::unordered_set<Market::Order*> m_issued_orders;

	// temp functions
	c_amount owned_assets_of_type(asset_id_t id) const;
	c_amount total_capacity() const;
}; // =============================================================================================

#endif
