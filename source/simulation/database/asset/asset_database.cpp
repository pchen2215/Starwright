#include "asset_database.h"

db::asset& db::AssetDatabase::operator[](id_t id) { return _assets[id]; }
const db::asset& db::AssetDatabase::operator[](id_t id) const { return _assets[id]; }
