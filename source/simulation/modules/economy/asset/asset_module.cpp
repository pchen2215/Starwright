#include "asset_module.h"

asset_ID AssetModule::create_asset() { _assets.emplace_back(); return _assets.size() - 1; }
asset& AssetModule::get_asset(asset_ID id) { return _assets[id]; }
const asset& AssetModule::get_asset(asset_ID id) const { return _assets[id]; }
