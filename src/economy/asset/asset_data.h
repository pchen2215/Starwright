#ifndef ASSET_DATA_H
#define ASSET_DATA_H

#include <fstream>
#include "asset.h"

class Asset;

class AssetData {
public:
	void load(std::istream& istr);
	void clear();

	void add_asset(const Asset& new_asset);

	size_t num_assets() const;

	void debug_print() const;

	Asset& operator[](unsigned int id);
	const Asset& operator[](unsigned int id) const;
private:
	static std::vector<Asset> assets_;
};

#endif