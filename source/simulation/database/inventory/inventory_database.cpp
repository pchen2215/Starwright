#include "inventory_database.h"

id_t db::InventoryDatabase::make_inventory(uint64 capacity) {
    return _inventories.emplace(capacity).idx();
}

void db::InventoryDatabase::destroy_inventory(id_t id) {
    _inventories.erase(id);
}

db::inventory& db::InventoryDatabase::get_inventory(id_t id) {
    return _inventories[id];
}

const db::inventory& db::InventoryDatabase::get_inventory(id_t id) const {
    return _inventories[id];
}
