#include "market.h"
#include "order.h"
#include <iostream>
#include <cassert>
#include <cmath>

Market::Market() {
	bids_ = new std::map<c_price, std::vector<Order*>>[1];
	asks_ = new std::map<c_price, std::vector<Order*>>[1];
}

Order* Market::bid(unsigned int item_id, c_price price, c_amount quantity) {
	Order* new_bid = new Order(this, buy, item_id, price, quantity);
	std::map<c_price, std::vector<Order*>>& asks = asks_[item_id];
	while (!asks.empty()) {
		if (asks.begin()->first > price) break;
		std::vector<Order*>& asks_at_price_level = asks.begin()->second;
		std::vector<c_amount> distribution(asks_at_price_level.size());
		bool level_cleared = distribute(new_bid->quantity(), asks_at_price_level, distribution);
		for (unsigned int i = 0; i < asks_at_price_level.size();) {
			fulfill_order(new_bid, asks_at_price_level[i], distribution[i]);
			if (asks_at_price_level[i]->quantity_ == 0) {
				distribution[i] = distribution.back();
				distribution.pop_back();
				remove_order(asks_at_price_level[i]);
				if (distribution.empty()) break;
			} else i++;
		}
		if (!level_cleared) break;
	}
	if (new_bid->quantity_ == 0) {
		delete new_bid;
		new_bid = nullptr;
	} else {
		new_bid->pos_ = bids_[item_id][price].size();
		bids_[item_id][price].push_back(new_bid);
	}
	return new_bid;
}
Order* Market::ask(unsigned int item_id, c_price price, c_amount quantity) {
	Order* new_ask = new Order(this, sell, item_id, price, quantity);
	std::map<c_price, std::vector<Order*>>& bids = bids_[item_id];
	while (!bids.empty()) {
		if (bids.rbegin()->first < price) break;
		std::vector<Order*>& bids_at_price_level = bids.rbegin()->second;
		std::vector<c_amount> distribution(bids_at_price_level.size());
		bool level_cleared = distribute(new_ask->quantity(), bids_at_price_level, distribution);
		for (unsigned int i = 0; i < bids_at_price_level.size();) {
			fulfill_order(bids_at_price_level[i], new_ask, distribution[i]);
			if (bids_at_price_level[i]->quantity_ == 0) {
				distribution[i] = distribution.back();
				distribution.pop_back();
				remove_order(bids_at_price_level[i]);
				if (distribution.empty()) break;
			} else i++;
		}
		if (!level_cleared) break;
	}
	if (new_ask->quantity_ == 0) {
		delete new_ask;
		new_ask = nullptr;
	} else {
		new_ask->pos_ = asks_[item_id][price].size();
		asks_[item_id][price].push_back(new_ask);
	}
	return new_ask;
}
void Market::remove_order(Order* order) {
	std::map<c_price, std::vector<Order*>>::iterator it;
	if (order->type_ == buy) {
		it = bids_[order->item_id_].find(order->price_);
		std::vector<Order*>& vec = it->second;
		if (vec.size() == 1) bids_[order->item_id_].erase(it);
		else {
			vec[order->pos_] = vec.back();
			vec[order->pos_]->pos_ = order->pos_;
			vec.pop_back();
		}
	} else {
		it = asks_[order->item_id_].find(order->price_);
		std::vector<Order*>& vec = it->second;
		if (vec.size() == 1) asks_[order->item_id_].erase(it);
		else {
			vec[order->pos_] = vec.back();
			vec[order->pos_]->pos_ = order->pos_;
			vec.pop_back();
		}
	}
	order->cancel();
	delete order;
}

void Market::print_market_state(unsigned int item_id) const {
	std::cout << "========== MARKET ==========\n";
	std::map<c_price, std::vector<Order*>>::const_reverse_iterator it = asks_[item_id].crbegin();
	c_amount items_offered = 0;
	while (it != asks_[item_id].crend()) {
		std::cout << "  SELL item " << item_id;
		for (unsigned int i = 0; i < it->second.size(); i++) {
			items_offered += it->second[i]->quantity_;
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
			items_offered += it->second[i]->quantity_;
		}
		std::cout << " x" << items_offered;
		std::cout << " @ $" << (float)it->first / 100 << "\n";
		it++;
	}
	std::cout << "============================\n";
}

void Market::fulfill_order(Order* bid, Order* ask, c_amount amount) const {
	// Ensure arguments are correct
	assert(bid->type_ == buy && ask->type_ == sell);
	assert(bid->quantity_ >= amount && ask->quantity_ >= amount);
	assert(bid->market_ == this && ask->market_ == this);
	// Exchange ownership of items
	bid->quantity_ -= amount;
	ask->quantity_ -= amount;
}
bool Market::distribute(c_amount desired, const std::vector<Order*>& orders, std::vector<c_amount>& distribution) const {
	bool orders_cleared = false;
	c_amount total_offered = 0;
	for (unsigned int i = 0; i < orders.size(); i++) {
		total_offered += orders[i]->quantity_;
		distribution[i] = orders[i]->quantity_;
	}
	if (total_offered > desired) {
		for (unsigned int i = 0; i < orders.size(); i++) {
			float weight = (float)orders[i]->quantity_ / total_offered;
			distribution[i] = (c_amount)std::ceil(desired * weight);
			total_offered -= orders[i]->quantity_;
			desired -= distribution[i];
		}
		assert(desired == 0);
	} else orders_cleared = true;
	return orders_cleared;
}