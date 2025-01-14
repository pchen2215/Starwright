#ifndef ASSET_H
#define ASSET_H

#include "defines.h"
#include <fstream>
#include <string>
#include <vector>
#include <set>

class Asset {
	friend class AssetManager;
public:
	const std::string& name() const;
	const std::string& description() const;
	c_amount volume() const;

	void set_name(const std::string& name);
	void set_description(const std::string& description);
	void set_volume(c_amount volume);
	void add_tag(const std::string& new_tag);
	void remove_tag(const std::string& tag);
private:
	asset_id_t id_ = 0;
	std::string name_ = "UNKNOWN_ASSET";
	std::string description_ = "UNKNOWN_ASSET";
	c_amount volume_ = 0; // volume of a single unit in hundredths of m^3
	std::set<std::string> tags_;
};

class AssetManager {
public:
	~AssetManager();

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