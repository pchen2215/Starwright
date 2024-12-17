#ifndef CORNUCOPIA_ORDER_H
#define CORNUCOPIA_ORDER_H 

#include "defines.h"
#include <stdlib.h>

class Market;
class Agent;
class Asset;
class Inventory;
class Order {
public:
	Order(c_amount quantity, c_amount price, Asset* item, Inventory* item_location);
	~Order();

	Agent* issuer() const;
	c_amount price() const;
	bool is_complete() const;

	unsigned int asset_id() const;
	c_amount quantity() const;

	void subtract_quantity(c_amount amount);

	bool is_bid() const;
	bool is_ask() const;

	Asset* item() const;
	Inventory* item_location() const;

	// TODO
	// function to change delivery address

	void cancel() const;

	friend class Market;
private:
	c_amount quantity_ = 0;
	c_amount price_ = 0;
	// Index of the order in its price level
	size_t pos_ = 0;
	Asset* item_ = nullptr;
	Inventory* item_location_ = nullptr;
};

#endif