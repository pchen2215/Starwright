#include "order.h"

Order::Order(const Market* market, OrderType type, unsigned int item_id, c_price price, c_amount quantity):
	market_(market), type_(type), item_id_(item_id), price_(price), quantity_(quantity), pos_(-1) { }

unsigned int Order::item_id() const	{ return item_id_; }
c_price Order::price() const		{ return price_; }
c_amount Order::quantity() const	{ return quantity_; }

void Order::cancel() { }