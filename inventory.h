#ifndef CORNUCOPIA_INVENTORY_H
#define CORNUCOPIA_INVENTORY_H

#include "defines.h"
#include <unordered_map>
#include <vector>

class Agent;
class Asset;
class Inventory {
public:
	Inventory();

	// temp function
	c_amount num_items_of_type(unsigned int asset_id) const;

	/*
	c_amount capacity() const;
	c_amount capacity_used() const;
	c_amount capacity_reserved() const;
	c_amount capacity_remaining() const;

	void set_capacity(c_amount new_capacity);

	void add_capacity(c_amount addend);
	void add_reservation(c_amount addend);
	void subtract_capacity(c_amount subtrahend);
	void subtract_reservation(c_amount subtrahend);

	bool asset_allowed(Asset* asset) const;
	bool asset_allowed(unsigned int asset_id) const;

	void allow_asset(unsigned int asset_id);
	void disallow_asset(unsigned int asset_id);
	*/

	void add_item(Asset* new_item, bool merge = true);
	// Removes asset completely or partially from inventory
	// Returns pointer to removed asset
	Asset* remove_item(Asset* item, c_amount amount = -1);
private:
	// Facility* location_ = nullptr;
	Agent* owner_ = nullptr;

	/*
	c_amount capacity_ = 0;
	c_amount capacity_used_ = 0;
	c_amount capacity_reserved_ = 0;
	bool* allowed_assets_ = nullptr;
	*/

	std::vector<Asset*>* items_;
};


#endif