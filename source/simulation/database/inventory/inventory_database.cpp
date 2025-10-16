#include "inventory_database.h"

InventoryDatabase::InventoryDatabase(): _asset_db(nullptr) { }
void InventoryDatabase::initialize(const db::AssetDatabase& asset_db) { _asset_db = &asset_db; }
inventory_ID InventoryDatabase::create_inventory() { return _inventories.insert(*_asset_db); }
void InventoryDatabase::destroy_inventory(inventory_ID id) { _inventories.erase(id); }
Inventory& InventoryDatabase::get_inventory(inventory_ID id) { return _inventories[id]; }
const Inventory& InventoryDatabase::get_inventory(inventory_ID id) const { return _inventories[id]; }
