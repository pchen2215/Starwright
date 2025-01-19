#ifndef ASSET_DATA_H
#define ASSET_DATA_H

#include <fstream>

class Asset;

class AssetData {
public:
	void load(std::istream& istr);
	void clear();

	void debug_print() const;

	Asset& operator[](unsigned int id);
	const Asset& operator[](unsigned int id) const;
private:
	static size_t num_assets_;
	static Asset* assets_;
};

#endif