#ifndef ASSET_DATA_H
#define ASSET_DATA_H

#include <fstream>
#include "asset.h"

class Asset;

class AssetData {
public: // ========================================================================================
    void load(std::istream& file);

    void clear();

    void add_asset(const Asset& new_asset);

    size_t num_assets() const;

    const std::unordered_set<asset_id_t>& assets_with_tag(const std::string& tag) const;

    Asset& operator[](asset_id_t id);
    const Asset& operator[](asset_id_t id) const;

    void debug_print() const;
private: // =======================================================================================
    static std::vector<Asset> m_assets;
    static std::unordered_map<std::string, std::unordered_set<asset_id_t>> m_assets_by_tags;
}; // =============================================================================================

#endif
