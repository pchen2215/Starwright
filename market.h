#ifndef CORNUCOPIA_MARKET_H
#define CORNUCOPIA_MARKET_H

#include "defines.h"
#include <map>
#include <vector>

class Order;
class Market {
public:
	Market();

	Order* bid(unsigned int item_id, c_price price, c_amount quantity);
	Order* ask(unsigned int item_id, c_price price, c_amount quantity);
	void remove_order(Order* order);

	void print_market_state(unsigned int item_id) const;
private:
	std::map<c_price, std::vector<Order*>>* bids_;
	std::map<c_price, std::vector<Order*>>* asks_;
	void fulfill_order(Order* bid, Order* ask, c_amount amount) const;
	// Generates a distribution scheme across a price level
	// Returns true if all orders will be cleared
	bool distribute(c_amount desired, const std::vector<Order*>& orders, std::vector<c_amount>& distribution) const;
};

#endif