#include "inventory.h"
#include <cassert>

// ================================================================================================
// CLASS INVENTORY IMPLEMENTATION

void Inventory::reserve(const std::string& asset_id, c_amount quantity) {
	items_[asset_id].reserved_ += quantity;
	// TODO: adjust capacity appropriately (use volume instead of absolute quantity)
	remaining_capacity_ -= quantity;
}
void Inventory::unreserve(const std::string& asset_id, c_amount quantity) {
	items_[asset_id].reserved_ -= quantity;
	// TODO: adjust capacity appropriately (use volume instead of absolute quantity)
	remaining_capacity_ += quantity;
}

void Inventory::add(const std::string& asset_id, c_amount quantity) {
	items_[asset_id].reserved_ -= quantity;
	items_[asset_id].avaliable_ += quantity;
}
void Inventory::direct_add(const std::string& asset_id, c_amount quantity) {
	items_[asset_id].avaliable_ += quantity;
	// TODO: adjust capacity appropriately (use volume instead of absolute quantity)
	remaining_capacity_ -= quantity;
}
void Inventory::remove(const std::string& asset_id, c_amount quantity) {
	items_[asset_id].avaliable_ -= quantity;
	// TODO: adjust capacity appropriately (use volume instead of absolute quantity)
	remaining_capacity_ += quantity;
}

void Inventory::freeze(const std::string& asset_id, c_amount quantity) {
	items_[asset_id].avaliable_ -= quantity;
	items_[asset_id].frozen_ += quantity;
}
void Inventory::unfreeze(const std::string& asset_id, c_amount quantity) {
	items_[asset_id].avaliable_ += quantity;
	items_[asset_id].frozen_ -= quantity;
}

void Inventory::set_max_capacity(c_amount new_capacity) {
	c_amount diff = 0;
	if (new_capacity != max_capacity_) {
		if (new_capacity > max_capacity_) {
			diff = new_capacity - max_capacity_;
			max_capacity_ += diff;
			remaining_capacity_ += diff;
		} else {
			diff = max_capacity_ - new_capacity;
			max_capacity_ -= diff;
			remaining_capacity_ -= diff;
		}
	}
}

bool Inventory::contains(const std::string& asset_id, bool consider_reservations) const {
	if (items_.find(asset_id) == items_.end()) return false;
	else if (consider_reservations)	return items_.at(asset_id).quantity() 
									+ items_.at(asset_id).reserved_ != 0;
	else return items_.at(asset_id).quantity() != 0;
}

// ================================================================================================