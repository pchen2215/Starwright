#include "market.h"
#include "order.h"
#include "asset.h"
#include "inventory.h"
#include <iostream>
#include <cassert>
#include <cmath>

Market::Market() {
	bids_ = new std::map<c_amount, std::vector<Order*>>[NUM_ASSET_TYPES];
	asks_ = new std::map<c_amount, std::vector<Order*>>[NUM_ASSET_TYPES];
}
Market::~Market() { delete[] bids_; delete[] asks_; }

Order* Market::bid(Inventory* inventory, Asset* item, c_amount price) {
	// Ensure arguments are correct
	assert(inventory != nullptr);
	assert(item != nullptr);
	assert(!item->exists());
	
	// TODO:
	// Reserve space in destination inventory

	Order* new_bid = new Order(item->quantity(), price, item, inventory);
	std::map<c_amount, std::vector<Order*>>& asks = asks_[item->type()];
	while (!asks.empty()) {
		if (asks.begin()->first > price) break;
		std::vector<Order*>& asks_at_price_level = asks.begin()->second;
		std::vector<c_amount> distribution(asks_at_price_level.size());
		bool level_cleared = distribute(new_bid->quantity(), asks_at_price_level, distribution);
		for (unsigned int i = 0; i < asks_at_price_level.size();) {
			fulfill_order(new_bid, asks_at_price_level[i], distribution[i]);
			if (asks_at_price_level[i]->is_complete()) {
				distribution[i] = distribution.back();
				distribution.pop_back();
				remove_order(asks_at_price_level[i]);
				if (distribution.empty()) break;
			} else i++;
		}
		if (!level_cleared) break;
	}
	if (new_bid->quantity() == 0) {
		delete new_bid;
		new_bid = nullptr;
	} else {
		new_bid->pos_ = bids_[item->type()][price].size();
		bids_[item->type()][price].push_back(new_bid);
	}
	return new_bid;
}
Order* Market::bid(Inventory* inventory, unsigned int asset_id, c_amount price, c_amount quantity) {
	Asset* wanted_item = new Asset(asset_id);
	wanted_item->set_owner(inventory->owner());
	wanted_item->set_quantity(quantity);
	return bid(inventory, wanted_item, price);
}

Order* Market::ask(Inventory* inventory, unsigned int asset_id, c_amount price, c_amount quantity) {
	// Ensure arguments are correct
	assert(inventory != nullptr);
	assert(asset_id <= NUM_ASSET_TYPES);
	assert(quantity <= inventory->free(asset_id)->quantity());

	inventory->freeze_asset(asset_id, quantity);
	Order* new_ask = new Order(quantity, price, inventory->frozen(asset_id), inventory);
	std::map<c_amount, std::vector<Order*>>& bids = bids_[asset_id];
	while (!bids.empty()) {
		if (bids.rbegin()->first < price) break;
		std::vector<Order*>& bids_at_price_level = bids.rbegin()->second;
		std::vector<c_amount> distribution(bids_at_price_level.size());
		bool level_cleared = distribute(new_ask->quantity(), bids_at_price_level, distribution);
		for (unsigned int i = 0; i < bids_at_price_level.size();) {
			fulfill_order(bids_at_price_level[i], new_ask, distribution[i]);
			if (bids_at_price_level[i]->is_complete()) {
				distribution[i] = distribution.back();
				distribution.pop_back();
				remove_order(bids_at_price_level[i]);
				if (distribution.empty()) break;
			} else i++;
		}
		if (!level_cleared) break;
	}
	if (new_ask->quantity() == 0) {
		delete new_ask;
		new_ask = nullptr;
	} else {
		new_ask->pos_ = asks_[asset_id][price].size();
		asks_[asset_id][price].push_back(new_ask);
	}
	return new_ask;
}

void Market::remove_order(Order* order) {
	std::map<c_amount, std::vector<Order*>>::iterator it;
	if (order->is_bid()) {
		it = bids_[order->asset_id()].find(order->price_);
		std::vector<Order*>& vec = it->second;
		if (vec.size() == 1) bids_[order->asset_id()].erase(it);
		else {
			vec[order->pos_] = vec.back();
			vec[order->pos_]->pos_ = order->pos_;
			vec.pop_back();
		}
	} else {
		it = asks_[order->asset_id()].find(order->price_);
		std::vector<Order*>& vec = it->second;
		if (vec.size() == 1) asks_[order->asset_id()].erase(it);
		else {
			vec[order->pos_] = vec.back();
			vec[order->pos_]->pos_ = order->pos_;
			vec.pop_back();
		}
	}
	if (!order->is_complete()) order->cancel();
	delete order;
}

void Market::print_market_state(unsigned int item_id) const {
	std::cout << "========== MARKET ==========\n";
	std::map<c_amount, std::vector<Order*>>::const_reverse_iterator it = asks_[item_id].crbegin();
	c_amount items_offered = 0;
	while (it != asks_[item_id].crend()) {
		std::cout << "  SELL item " << item_id;
		for (unsigned int i = 0; i < it->second.size(); i++) {
			items_offered += it->second[i]->quantity();
		}
		std::cout << " x" << items_offered;
		std::cout << " @ $" << (float)it->first / 100 << "\n";
		it++;
	}
	it = bids_[item_id].crbegin();
	items_offered = 0;
	while (it != bids_[item_id].crend()) {
		std::cout << "  BUY item " << item_id;
		for (unsigned int i = 0; i < it->second.size(); i++) {
			items_offered += it->second[i]->quantity();
		}
		std::cout << " x" << items_offered;
		std::cout << " @ $" << (float)it->first / 100 << "\n";
		it++;
	}
	std::cout << "============================\n";
}

void Market::fulfill_order(Order* bid, Order* ask, c_amount amount) {
	// Ensure arguments are correct
	assert(bid->is_bid() && ask->is_ask());
	assert(bid->quantity() >= amount && ask->quantity() >= amount);
	// Take items from seller
	bool ask_cleared = ask->item()->quantity() == amount;
	Asset* sold_item = ask->item_location()->remove_item(ask->item(), amount);
	if (ask_cleared) {
		ask->item_ = new Asset(sold_item->type());
		ask->item_->set_owner(sold_item->owner());
		ask->item_->set_location(ask->item_location());
	}
	ask->subtract_quantity(amount);
	// Give items to buyer
	sold_item->set_owner(bid->issuer());
	sold_item->unfreeze();
	bid->item_location()->add_item(sold_item);
	bid->subtract_quantity(amount);

	// WIP
	// TODO
	// Once money system is in place, exchange money from buyer to seller
}
bool Market::distribute(c_amount desired, const std::vector<Order*>& orders, std::vector<c_amount>& distribution) const {
	bool orders_cleared = false;
	c_amount total_offered = 0;
	for (unsigned int i = 0; i < orders.size(); i++) {
		total_offered += orders[i]->quantity();
		distribution[i] = orders[i]->quantity();
	}
	if (total_offered > desired) {
		for (unsigned int i = 0; i < orders.size(); i++) {
			float weight = (float)orders[i]->quantity() / total_offered;
			distribution[i] = (c_amount)std::ceil(desired * weight);
			total_offered -= orders[i]->quantity();
			desired -= distribution[i];
		}
		assert(desired == 0);
	} else orders_cleared = true;
	return orders_cleared;
}