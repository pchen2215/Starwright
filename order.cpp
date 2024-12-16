#include "order.h"
#include "asset.h"
#include "inventory.h"

Order::Order(Agent* issuer, Market* market, c_amount price, Asset* item, Inventory* deliver_to):
	issuer_(issuer), market_(market), price_(price), item_(item), deliver_to_(deliver_to) { }
Order::~Order() { delete item_; }

Agent* Order::issuer() const	{ return issuer_; }
Market* Order::market() const	{ return market_; }
c_amount Order::price() const	{ return price_; }
bool Order::is_complete() const { return item_->quantity() == 0; }

unsigned int Order::asset_id() const	{ return item_->type(); }
c_amount Order::quantity() const		{ return item_->quantity(); }

bool Order::is_bid() const { return deliver_to_ != nullptr; }
bool Order::is_ask() const { return deliver_to_ == nullptr; }

Asset* Order::item() const				{ return item_; }
Inventory* Order::deliver_to() const	{ return deliver_to_; }

void Order::cancel() const {
	if (is_bid()) {
		// TODO
		// this function should tell the destination
		// to deallocate the space that was reserved
		// for this item
	} else {
		item_->unfreeze();
		item_->attempt_merge();
	}
}