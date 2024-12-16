#include "asset.h"
#include "inventory.h"
#include <cassert>

unsigned int AssetType::id() const { return id_; }
double AssetType::volume() const { return volume_; }

Asset::Asset(const unsigned int type_):
	type_(type_) { }

unsigned int Asset::type() const { return type_; }
Agent* Asset::owner() const { return owner_; }
Inventory* Asset::location() const { return location_; }
c_amount Asset::quantity() const { return quantity_; }
bool Asset::is_frozen() const { return frozen_; }
bool Asset::exists() const { return location_ != nullptr; }

void Asset::set_owner(Agent* new_owner) { owner_ = new_owner; }
void Asset::set_quantity(c_amount new_quantity) { quantity_ = new_quantity; }
void Asset::set_location(Inventory* new_location) { location_ = new_location; }
void Asset::freeze() { frozen_ = true; }
void Asset::unfreeze() { frozen_ = false; }

void Asset::add_quantity(c_amount addend) { quantity_ += addend; }
void Asset::subtract_quantity(c_amount subtrahend) { assert(subtrahend <= quantity_); quantity_ -= subtrahend; }

Asset* Asset::split(c_amount amount) {
	this->subtract_quantity(amount);
	Asset* new_asset;
	new_asset = new Asset(this->type_);
	new_asset->owner_ = this->owner_;
	new_asset->quantity_ = amount;
	new_asset->frozen_ = this->frozen_;
	return new_asset;
}
void Asset::attempt_merge() {
	assert(exists());
	location_->remove_item(this);
	if (quantity_ != 0) location_->add_item(this);
}