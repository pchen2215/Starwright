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
	~Market();
	// Order creation functions return pointer to the new order, or nullptr if it was filled immediately
	Order* bid(Inventory* inventory, Asset* item, c_amount price);
	Order* bid(Inventory* inventory, unsigned int asset_id, c_amount price, c_amount quantity);
	Order* ask(Inventory* inventory, unsigned int asset_id, c_amount price, c_amount quantity);

	void remove_order(Order* order);

	// temp function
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