#include "inventory.h"
#include "asset.h"
#include "agent.h"
#include <cassert>

c_amount Inventory::num_items_of_type(unsigned int asset_id) const {
	c_amount amount = 0;
	std::unordered_map<unsigned int, InventoryBin>::const_iterator it = items_.find(asset_id);
	if (it != items_.end()) {
		if (it->second.free != nullptr) amount += it->second.free->quantity();
		if (it->second.frozen != nullptr) amount += it->second.frozen->quantity();
	}
	return amount;
}


Agent* Inventory::owner() const { return owner_; }
Asset* Inventory::free(unsigned int asset_id) const { return items_.find(asset_id)->second.free; }
Asset* Inventory::frozen(unsigned int asset_id) const { return items_.find(asset_id)->second.frozen; }

void Inventory::set_owner(Agent* new_owner) { 
	owner_ = new_owner;
	std::unordered_map<unsigned int, InventoryBin>::iterator it = items_.begin();
	while (it != items_.end()) {
		if (it->second.free != nullptr) it->second.free->set_owner(new_owner);
		if (it->second.frozen != nullptr) it->second.frozen->set_owner(new_owner);
		it++;
	}
}

void Inventory::freeze_asset(unsigned int asset_id, c_amount amount) {
	// Ensure arguments are correct
	assert(asset_id <= NUM_ASSET_TYPES);
	assert(amount <= items_[asset_id].free->quantity());

	InventoryBin& bin = items_[asset_id];
	if (bin.free != nullptr) {
		if (amount == bin.free->quantity()) {
			if (bin.frozen == nullptr) {
				bin.frozen = bin.free;
				bin.frozen->freeze();
			} else {
				bin.frozen->add_quantity(bin.free->quantity());
				delete bin.free;
			}
			bin.free = nullptr;
		} else {
			if (bin.frozen == nullptr) {
				bin.frozen = bin.free->split(amount, true);
				bin.frozen->freeze();
			} else bin.frozen->add_quantity(amount);
			bin.free->subtract_quantity(amount);
		}
	}
}
void Inventory::unfreeze_asset(unsigned int asset_id, c_amount amount) {
	// Ensure arguments are correct
	assert(asset_id <= NUM_ASSET_TYPES);
	assert(amount <= items_[asset_id].frozen->quantity());

	InventoryBin& bin = items_[asset_id];
	if (bin.frozen != nullptr) {
		if (amount == bin.frozen->quantity()) {
			if (bin.free == nullptr) {
				bin.free = bin.frozen;
				bin.free->unfreeze();
			} else bin.free->add_quantity(bin.frozen->quantity());
			delete bin.frozen;
			bin.frozen = nullptr;
		} else {
			if (bin.free == nullptr) {
				bin.free = bin.frozen->split(amount, true);
				bin.free->unfreeze();
			} else bin.free->add_quantity(amount);
			bin.frozen->subtract_quantity(amount);
		}
	}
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

Asset* Inventory::add_item(Asset* new_item) {
	// Ensure argument is correct
	assert(new_item->owner() == owner_);

	Asset* added_item = new_item;
	InventoryBin& bin = items_[new_item->type()];
	Asset** target_slot = nullptr;
	if (new_item->is_frozen()) target_slot = &bin.frozen;
	else target_slot = &bin.free;

	if (*target_slot == nullptr) {
		*target_slot = new_item;
		new_item->set_location(this);
	} else {
		(*target_slot)->add_quantity(new_item->quantity());
		delete new_item;
		added_item = *target_slot;
	}
	return added_item;
}
Asset* Inventory::remove_item(unsigned int asset_id, c_amount amount) {
	// Ensure arguments are correct
	assert(asset_id <= NUM_ASSET_TYPES);
	assert(amount <= items_[asset_id].free->quantity());

	InventoryBin& bin = items_[asset_id];
	Asset* removed_item = bin.free;
	if (amount == removed_item->quantity()) {
		bin.free = nullptr;
		removed_item->set_location(nullptr);
		if (bin.frozen == nullptr) items_.erase(asset_id);
	} else removed_item = removed_item->split(amount);

	// TODO:
	// At this point, once capacity mechanics are implemented the Inventory should
	// reduce its filled capacity by the volume of the removed item.

	return removed_item;
}
Asset* Inventory::remove_item(Asset* item, c_amount amount) {
	// Ensure arguments are correct
	assert(item->exists() && item->location() == this);
	assert(amount <= item->quantity());

	if (amount == item->quantity()) {
		InventoryBin& bin = items_[item->type()];
		if (bin.free == item) bin.free = nullptr;
		else bin.frozen = nullptr;
		item->set_location(nullptr);
		if (bin.free == nullptr && bin.frozen == nullptr) items_.erase(item->type());
	} item = item->split(amount);

	// TODO:
	// At this point, once capacity mechanics are implemented the Inventory should
	// reduce its filled capacity by the volume of the removed item.

	return item;
}