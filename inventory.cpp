#include "inventory.h"
#include "asset.h"
#include <cassert>

Inventory::Inventory() {
	items_ = new std::vector<Asset*>[NUM_ASSET_TYPES];
}

c_amount Inventory::num_items_of_type(unsigned int asset_id) const {
	c_amount amount = 0;
	std::vector<Asset*>& vec = items_[asset_id];
	for (unsigned int i = 0; i < vec.size(); i++) {
		amount += vec[i]->quantity_;
	}
	return amount;
}

/*
c_amount Inventory::capacity() const { return capacity_; }

void Inventory::set_capacity(c_amount new_capacity) { capacity_ = new_capacity; }

void Inventory::add_capacity(c_amount addend) { capacity_ += addend; }
void Inventory::subtract_capacity(c_amount subtrahend) { assert(subtrahend <= capacity_); capacity_ -= subtrahend; }

bool Inventory::asset_allowed(Asset* asset) const { return allowed_assets_[asset->type_]; }
bool Inventory::asset_allowed(unsigned int asset_id) const { return allowed_assets_[asset_id]; }

void Inventory::allow_asset(unsigned int asset_id) { allowed_assets_[asset_id] = true; }
void Inventory::disallow_asset(unsigned int asset_id) { allowed_assets_[asset_id] = false; }
*/

void Inventory::add_item(Asset* new_item, bool merge) {
	std::vector<Asset*>& vec = items_[new_item->type_];
	// If attempting merging, search for nonfrozen asset to merge into
	if (!vec.empty() && merge) for (unsigned int i = 0; i < vec.size(); i++) {
		if (!vec[i]->frozen_) {
			vec[i]->quantity_ += new_item->quantity_;
			delete new_item;
			new_item = nullptr;
			break;
		}
	}
	// If not merged/not merging, push into vector
	if (new_item != nullptr) {
		new_item->location_ = this;
		new_item->pos_ = vec.size();
		vec.push_back(new_item);
	}
}
Asset* Inventory::remove_item(Asset* item, c_amount amount) {
	Asset* removed_item = item;
	std::vector<Asset*>& vec = items_[item->type_];
	// Complete removal of asset
	if (amount >= item->quantity_) {
		if (vec.size() == 1) vec.clear();
		else {
			vec[item->pos_] = vec.back();
			vec[item->pos_]->pos_ = item->pos_;
			vec.pop_back();
		}
	// Partial removal of asset
	} else removed_item = item->split(amount);
	return removed_item;
}