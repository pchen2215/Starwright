#include "agent.h"
#include "inventory.h"
#include <iostream>
#include <cmath>

// ================================================================================================
// CLASS MARKET IMPLEMENTATION

Market::Market(Location& location):
	location_(location) { }

Market::Order* Market::bid(Agent& issuer, asset_id_t asset_id, c_amount price,
	c_amount quantity, Inventory& deliver_to) {
	Order* new_bid = new BuyOrder(*this, issuer, asset_id, price, quantity, deliver_to);
	// TODO: reserve capacity in destination inventory
	deliver_to.reserve(asset_id, quantity);
	return create_order(new_bid);
}
Market::Order* Market::ask(Agent& issuer, asset_id_t asset_id, c_amount price,
	c_amount quantity, Inventory& item_location) {
	Order* new_ask = new SellOrder(*this, issuer, asset_id, price, quantity, item_location);
	// freeze items in their current inventory
	item_location.freeze(asset_id, quantity);
	return create_order(new_ask);
}

void Market::remove_order(Order& order) {
	// load order book
	std::unordered_map<asset_id_t, std::map<c_amount, std::vector<Order*>>>* order_book;
	if (order.is_bid()) order_book = &bids_;
	else order_book = &asks_;
	// delete order
	std::map<c_amount, std::vector<Order*>>::iterator it
		= (*order_book)[order.asset_id_].find(order.price_);
	std::vector<Order*>& vec = it->second;
	if (vec.size() == 1) (*order_book)[order.asset_id_].erase(it);
	else {
		vec[order.pos_] = vec.back();
		vec[order.pos_]->pos_ = order.pos_;
		vec.pop_back();
	}
	delete &order;
}

Market::Order* Market::create_order(Order* new_order) {
	// load order book
	std::map<c_amount, std::vector<Order*>>* order_book;
	if (new_order->is_bid()) order_book = &asks_[new_order->asset_id_];
	else order_book = &bids_[new_order->asset_id_];
	// while the order book is not empty, go to the best price level in the order book
	while (!order_book->empty()) {
		// break if the best price in the order book is not sufficient to fulfill the new order
		if (new_order->is_bid()) {
			if (order_book->rbegin()->first > new_order->price_) break;
		} else if (order_book->begin()->first < new_order->price_) break;
		// distribute quantity of new order across the orders of the current price level
		std::vector<Order*>* price_level;
		if (new_order->is_bid()) price_level = &order_book->begin()->second;
		else price_level = &order_book->rbegin()->second;
		std::vector<c_amount> distribution(price_level->size());
		bool level_cleared = distribute(new_order->quantity(), *price_level, distribution);
		// fulfill the new order with the orders of the current price level
		for (size_t i = 0; i < price_level->size();) {
			fulfill_order(new_order, (*price_level)[i], distribution[i]);
			// if the order was completely filled, delete it from the order book
			if ((*price_level)[i]->is_complete()) {
				distribution[i] = distribution.back();
				distribution.pop_back();
				remove_order(*(*price_level)[i]);
				if (distribution.empty()) break;
			} else i++;
		}
		// if the price level was not completely cleared, the new order was completely filled
		if (!level_cleared) break;
	}
	// if the new order was completely filled, return nullptr
	if (new_order->is_complete()) {
		delete new_order;
		new_order = nullptr;
	// if the new order was not completely filled, add it to the order book
	} else {
		if (new_order->is_bid()) {
			new_order->pos_ = bids_[new_order->asset_id_][new_order->price_].size();
			bids_[new_order->asset_id_][new_order->price_].push_back(new_order);
		} else {
			new_order->pos_ = asks_[new_order->asset_id_][new_order->price_].size();
			asks_[new_order->asset_id_][new_order->price_].push_back(new_order);
		}
	}
	return new_order;
}
void Market::fulfill_order(Order* bid, Order* ask, c_amount quantity) {
	if (bid->is_ask()) std::swap(bid, ask);
	// remove items from seller inventory
	ask->inventory_->unfreeze(ask->asset_id_, quantity);
	ask->inventory_->remove(ask->asset_id_, quantity);
	ask->quantity_ -= quantity;
	// add items to buyer inventory
	bid->inventory_->add(bid->asset_id_, quantity);
	bid->quantity_ -= quantity;
	// TODO: transfer money from buyer to seller
}

bool Market::distribute(c_amount desired, const std::vector<Order*>& orders, 
	std::vector<c_amount>& distribution) const {
	bool orders_cleared = false;
	c_amount total_offered = 0;
	for (size_t i = 0; i < orders.size(); i++) {
		total_offered += orders[i]->quantity();
		distribution[i] = orders[i]->quantity();
	}
	if (total_offered > desired) {
		for (size_t i = 0; i < orders.size(); i++) {
			float weight = (float)orders[i]->quantity() / total_offered;
			distribution[i] = (c_amount)std::ceil(desired * weight);
			total_offered -= orders[i]->quantity();
			desired -= distribution[i];
		}
	} else orders_cleared = true;
	return orders_cleared;
}

// ================================================================================================

void Market::print_market_state(asset_id_t asset_id) const {
	std::cout << "========== MARKET ==========\n";
	std::map<c_amount, std::vector<Order*>>::const_reverse_iterator it
		= asks_.at(asset_id).crbegin();
	c_amount items_offered = 0;
	while (it != asks_.at(asset_id).crend()) {
		std::cout << "  SELL " << asset_id;
		for (unsigned int i = 0; i < it->second.size(); i++) {
			items_offered += it->second[i]->quantity();
		}
		std::cout << " x" << items_offered;
		std::cout << " @ $" << (float)it->first / 100 << "\n";
		it++;
	}
	it = bids_.at(asset_id).crbegin();
	items_offered = 0;
	while (it != bids_.at(asset_id).crend()) {
		std::cout << "  BUY " << asset_id;
		for (unsigned int i = 0; i < it->second.size(); i++) {
			items_offered += it->second[i]->quantity();
		}
		std::cout << " x" << items_offered;
		std::cout << " @ $" << (float)it->first / 100 << "\n";
		it++;
	}
	std::cout << "============================\n";
}

// ================================================================================================
// CLASS ORDER IMPLEMENTATION

Market::Order::Order(const Market& market, Agent& issuer, asset_id_t asset_id,
	c_amount price, c_amount quantity, Inventory& inventory):
	market_(market), issuer_(issuer), asset_id_(asset_id),
	price_(price), quantity_(quantity), inventory_(&inventory) {
}

Market::BuyOrder::BuyOrder(const Market& market, Agent& issuer, asset_id_t asset_id,
	c_amount price, c_amount quantity, Inventory& deliver_to):
	Order(market, issuer, asset_id, price, quantity, deliver_to) {
}

Market::SellOrder::SellOrder(const Market& market, Agent& issuer, asset_id_t asset_id,
	c_amount price, c_amount quantity, Inventory& item_location):
	Order(market, issuer, asset_id, price, quantity, item_location) {
}

Market::Order::~Order() { issuer_.remove_order(*this); }
Market::BuyOrder::~BuyOrder() { if (!is_complete()) inventory_->unreserve(asset_id_, quantity_); }
Market::SellOrder::~SellOrder() { if (!is_complete()) inventory_->unfreeze(asset_id_, quantity_); }

asset_id_t Market::Order::asset_id() const { return asset_id_; }
c_amount Market::Order::quantity() const { return quantity_; }
c_amount Market::Order::price() const { return price_; }
Inventory& Market::Order::inventory() { return *inventory_; }
const Inventory& Market::Order::inventory() const { return *inventory_; }

bool Market::Order::is_bid() const { return false; }
bool Market::BuyOrder::is_bid() const { return true; }
bool Market::Order::is_ask() const { return false; }
bool Market::SellOrder::is_ask() const { return true; }
bool Market::Order::is_complete() const { return quantity_ == 0; }

void Market::BuyOrder::set_destination(Inventory* new_destination) {
	inventory_->unreserve(asset_id_, quantity_);
	inventory_ = new_destination;
	inventory_->reserve(asset_id_, quantity_);
}

// ================================================================================================