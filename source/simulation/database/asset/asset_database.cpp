#include "asset_database.h"

db::asset& db::AssetDatabase::operator[](asset_ID id) { return _assets[id]; }
const db::asset& db::AssetDatabase::operator[](asset_ID id) const { return _assets[id]; }
