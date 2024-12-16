#ifndef CORNUCOPIA_MARKET_H
#define CORNUCOPIA_MARKET_H

#include "defines.h"
#include <map>
#include <vector>

class Order;
class Agent;
class Asset;
class Inventory;
class Market {
public:
	Market();

	Order* bid(Agent* issuer, Asset* item, c_amount price, Inventory* deliver_to);
	Order* ask(Agent* issuer, Asset* item, c_amount price);
	void remove_order(Order* order);

	// Debugging
	void print_market_state(unsigned int item_id) const;
private:
	std::map<c_amount, std::vector<Order*>>* bids_ = nullptr;
	std::map<c_amount, std::vector<Order*>>* asks_ = nullptr;

	void fulfill_order(Order* bid, Order* ask, c_amount amount);
	// Generates a distribution scheme across a price level
	// Returns true if all orders will be cleared
	bool distribute(c_amount desired, const std::vector<Order*>& orders, std::vector<c_amount>& distribution) const;
};

#endif