#ifndef CORNUCOPIA_INVENTORY_H
#define CORNUCOPIA_INVENTORY_H

#include "defines.h"
#include <unordered_map>

class Agent;
class Asset;

struct InventoryBin {
public:
	Asset* free = nullptr;
	Asset* frozen = nullptr;
};

class Inventory {
public:
	// temp function
	c_amount num_items_of_type(unsigned int asset_id) const;

	Agent* owner() const;
	Asset* free(unsigned int asset_id) const;
	Asset* frozen(unsigned int asset_id) const;

	void set_owner(Agent* new_owner);

	void freeze_asset(unsigned int asset_id, c_amount amount);
	void unfreeze_asset(unsigned int asset_id, c_amount amount);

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

	Asset* add_item(Asset* new_item);
	// Only removes items that are not frozen
	Asset* remove_item(unsigned int asset_id, c_amount amount);
	Asset* remove_item(Asset* item, c_amount amount);
private:
	// Facility* location_ = nullptr;
	Agent* owner_ = nullptr;

	/*
	c_amount capacity_ = 0;
	c_amount capacity_used_ = 0;
	c_amount capacity_reserved_ = 0;
	std::unordered_set<unsigned int> allowed_assets_;
	*/

	std::unordered_map<unsigned int, InventoryBin> items_;
	// std::unordered_map<unsigned int, c_amount> reservations_;
};


#endif