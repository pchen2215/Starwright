#include "order.h"
#include "asset.h"
#include "inventory.h"
#include <cassert>

Order::Order(c_amount quantity, c_amount price, Asset* item, Inventory* item_location):
	quantity_(quantity), price_(price), item_(item), item_location_(item_location) { }
Order::~Order() { if(is_bid()) delete item_; }

Agent* Order::issuer() const	{ return item_->owner(); }
c_amount Order::price() const	{ return price_; }
bool Order::is_complete() const { return quantity_ == 0; }

unsigned int Order::asset_id() const	{ return item_->type(); }
c_amount Order::quantity() const		{ return quantity_; }

void Order::subtract_quantity(c_amount amount) { 
	assert(amount <= quantity_); 
	quantity_ -= amount;
	if (is_bid()) item_->subtract_quantity(amount);
}

bool Order::is_bid() const { return !item_->exists(); }
bool Order::is_ask() const { return item_->exists(); }

Asset* Order::item() const				{ return item_; }
Inventory* Order::item_location() const { return item_location_; }

void Order::cancel() const {
	if (!is_complete()) {
		if (is_bid()) {
			// TODO
			// this function should tell the destination
			// to deallocate the space that was reserved
			// for this item
		} else item_location_->unfreeze_asset(item_->type(), quantity_);
	}
	// TODO
	// Remove this order from Agent's list of their orders
}