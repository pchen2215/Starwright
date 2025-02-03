#ifndef ASSET_DATA_H
#define ASSET_DATA_H

#include <fstream>
#include "asset.h"

class Asset;

class AssetData {
public: // ========================================================================================
	void load(std::istream& file);
	inline void clear()	{ m_assets.clear(); m_assets_by_tags.clear(); }

	void add_asset(const Asset& new_asset);

	inline size_t num_assets() const
		{ return m_assets.size(); }
	const std::unordered_set<asset_id_t>& assets_with_tag(const std::string& tag) const
		{ return m_assets_by_tags[tag]; }

	void debug_print() const;

	inline Asset& operator[](asset_id_t id)
		{ return m_assets[id]; }
	inline const Asset& operator[](asset_id_t id) const
		{ return m_assets[id]; }
private: // =======================================================================================
	static std::vector<Asset> m_assets;
	static std::unordered_map<std::string, std::unordered_set<asset_id_t>> m_assets_by_tags;
}; // =============================================================================================

#endif
