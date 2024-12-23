#ifndef CORNUCOPIA_INVENTORY_H
#define CORNUCOPIA_INVENTORY_H

#include "defines.h"
#include <string>
#include <unordered_map>

class Inventory {
public:
	// ============================================================================================
	// Class Item handles storage of a specific Asset
	class Item {
		friend class Inventory;
	public:
		c_amount reserved() const	{ return reserved_; }
		c_amount quantity() const	{ return avaliable_ + frozen_; }
		c_amount avaliable() const	{ return avaliable_; }
		c_amount frozen() const		{ return frozen_; }
	private:
		c_amount reserved_ = 0;
		c_amount avaliable_ = 0;
		c_amount frozen_ = 0;
	};
	// ============================================================================================
	c_amount max_capacity() const		{ return max_capacity_; }
	c_amount remaining_capacity() const { return remaining_capacity_; }
	c_amount occupied_capacity() const	{ return max_capacity_ - remaining_capacity_; }
	
	bool contains(const std::string& asset_id, bool consider_reservations = false) const;

	Item& operator[](const std::string& asset_id)				{ return items_[asset_id]; }
	const Item& operator[](const std::string& asset_id) const	{ return items_.at(asset_id); }
	// ============================================================================================
	void reserve(const std::string& asset_id, c_amount quantity);
	void unreserve(const std::string& asset_id, c_amount quantity);

	// add items that have been reserved
	void add(const std::string& asset_id, c_amount quantity);
	// add items without reservation
	void direct_add(const std::string& asset_id, c_amount quantity);
	void remove(const std::string& asset_id, c_amount quantity);

	void freeze(const std::string& asset_id, c_amount quantity);
	void unfreeze(const std::string& asset_id, c_amount quantity);

	void set_max_capacity(c_amount new_capacity);
	// ============================================================================================
private:
	std::unordered_map<std::string, Item> items_;
	c_amount max_capacity_ = 0;
	c_amount remaining_capacity_ = 0;
};

#endif