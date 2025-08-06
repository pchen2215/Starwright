#include "asset_module.h"

asset_ID AssetModule::create_asset(const std::string& name, uint64 size) {
    _assets.emplace_back(name, size);
    return _assets.size() - 1;
}

const asset& AssetModule::get_asset(asset_ID id) const { return _assets[id]; }
void AssetModule::set_name(asset_ID id, const std::string& name) { _assets[id].name = name; }
void AssetModule::set_size(asset_ID id, uint64 size) { _assets[id].size = size; }
