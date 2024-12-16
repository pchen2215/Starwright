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
	Order(Agent* issuer, Market* market, c_amount price, Asset* item, Inventory* deliver_to = nullptr );
	~Order();

	Agent* issuer() const;
	Market* market() const;
	c_amount price() const;
	bool is_complete() const;

	unsigned int asset_id() const;
	c_amount quantity() const;
	
	bool is_bid() const;
	bool is_ask() const;

	Asset* item() const;
	Inventory* deliver_to() const;

	// TODO
	// function to change delivery address

	void cancel() const;

	friend class Market;
protected:
	Agent* issuer_ = nullptr;
	Market* market_ = nullptr;
	c_amount price_ = 0;
	// Index of the order in its price level
	size_t pos_ = 0;

	Asset* item_ = nullptr;
	Inventory* deliver_to_ = nullptr;
};

#endif