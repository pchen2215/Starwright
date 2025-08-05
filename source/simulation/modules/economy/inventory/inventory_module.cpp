#include "inventory_module.h"

InventoryModule::InventoryModule(): _asset_module(nullptr) { }
void InventoryModule::initialize(const AssetModule& asset_module) { _asset_module = &asset_module; }
inventory_ID InventoryModule::create_inventory() { return _inventories.insert(*_asset_module); }
void InventoryModule::destroy_inventory(inventory_ID id) { _inventories.erase(id); }
Inventory& InventoryModule::get_inventory(inventory_ID id) { return _inventories[id]; }
const Inventory& InventoryModule::get_inventory(inventory_ID id) const { return _inventories[id]; }
