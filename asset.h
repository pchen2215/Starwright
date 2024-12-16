#ifndef CORNUCOPIA_ASSET_H
#define CORNUCOPIA_ASSET_H

#include "defines.h"
#include <stdlib.h>
#include <string>

class Agent;
class Inventory;
class AssetType {
public:
	unsigned int id() const;
	double volume() const;

	friend class Asset;
private:
	unsigned int id_;
	std::string name_;
	double volume_;
};

class Asset {
public:
	Asset(unsigned int type_ = 0);

	unsigned int type() const;
	Agent* owner() const;
	Inventory* location() const;
	c_amount quantity() const;
	bool is_frozen() const;
	bool exists() const;

	void set_owner(Agent* new_owner);
	void set_quantity(c_amount new_quantity);
	void set_location(Inventory* new_location);
	void freeze();
	void unfreeze();

	void add_quantity(c_amount addend);
	void subtract_quantity(c_amount subtrahend);

	// Splits the given amount from an asset and returns the new asset
	// Will copy asset type, ownership, and frozen status
	Asset* split(c_amount amount);
	void attempt_merge();

	friend class Inventory;
private:
	const unsigned int type_;
	Agent* owner_ = nullptr;
	Inventory* location_ = nullptr;
	c_amount quantity_ = 0;
	bool frozen_ = false;
	// Index of the asset in its inventory
	size_t pos_ = 0;
};

#endif