#include "inventory_database.h"

db::InventoryDatabase::InventoryDatabase(): _asset_db(nullptr) { }
void db::InventoryDatabase::initialize(const AssetDatabase& asset_db) { _asset_db = &asset_db; }
id_t db::InventoryDatabase::create_inventory() { return _inventories.insert(*_asset_db); }
void db::InventoryDatabase::destroy_inventory(id_t id) { _inventories.erase(id); }
db::Inventory& db::InventoryDatabase::get_inventory(id_t id) { return _inventories[id]; }
const db::Inventory& db::InventoryDatabase::get_inventory(id_t id) const { return _inventories[id]; }
