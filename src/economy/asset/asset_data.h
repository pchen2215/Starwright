#ifndef ASSET_DATA_H
#define ASSET_DATA_H

#include <fstream>
#include "asset.h"

class Asset;

class AssetData {
public: // ========================================================================================
	void load(std::istream& file);
	inline void clear()	{ assets_.clear(); assets_by_tag_.clear(); }

	void add_asset(const Asset& new_asset);

	inline size_t num_assets() const { return assets_.size(); }
	const std::unordered_set<asset_id_t>& assets_with_tag(const std::string& tag) const
		{ return assets_by_tag_[tag]; }

	void debug_print() const;

	inline Asset& operator[](asset_id_t id) { return assets_[id]; }
	inline const Asset& operator[](asset_id_t id) const	{ return assets_[id]; }
private: // =======================================================================================
	static std::vector<Asset> assets_;
	static std::unordered_map<std::string, std::unordered_set<asset_id_t>> assets_by_tag_;
}; // =============================================================================================

#endif
