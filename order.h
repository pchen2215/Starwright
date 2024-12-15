#ifndef CORNUCOPIA_ORDER_H
#define CORNUCOPIA_ORDER_H 

#include "defines.h"
#include <stdlib.h>

enum OrderType { null, buy, sell };
class Market;
class Order {
public:
	Order(const Market* market = nullptr, OrderType type = null, unsigned int item_id = 0, c_price price = 0, c_amount quantity = 0);

	unsigned int item_id() const;
	c_price price() const;
	c_amount quantity() const;

	void cancel();

	friend class Market;
protected:
	const Market* market_;
	OrderType type_;
	unsigned int item_id_;
	c_price price_;
	c_amount quantity_;
	// Index of the order in its price level
	size_t pos_;
};

#endif