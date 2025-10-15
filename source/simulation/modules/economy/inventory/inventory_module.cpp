#include "inventory_module.h"

InventoryModule::InventoryModule(): _asset_db(nullptr) { }
void InventoryModule::initialize(const db::AssetDatabase& asset_db) { _asset_db = &asset_db; }
inventory_ID InventoryModule::create_inventory() { return _inventories.insert(*_asset_db); }
void InventoryModule::destroy_inventory(inventory_ID id) { _inventories.erase(id); }
Inventory& InventoryModule::get_inventory(inventory_ID id) { return _inventories[id]; }
const Inventory& InventoryModule::get_inventory(inventory_ID id) const { return _inventories[id]; }
