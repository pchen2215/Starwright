#include "inventory.h"

db::Inventory::Inventory(const AssetDatabase& asset_db, uint64 capacity):
    _asset_db(asset_db), _capacity(capacity), _occupied(0) { }

void db::Inventory::add_item(id_t asset, uint64 quantity) {
    _occupied += _asset_db.get_asset(asset).size * quantity;
    assert(_occupied <= _capacity);
    _items[asset] += quantity;
}

void db::Inventory::remove_item(id_t asset) {
    _occupied -= _asset_db.get_asset(asset).size * item_quantity(asset);
    _items.erase(asset);
}

void db::Inventory::remove_item(id_t asset, uint64 quantity) {
    assert(quantity <= _items[asset]);
    _occupied -= _asset_db.get_asset(asset).size * quantity;
    _items[asset] -= quantity;
}

uint64 db::Inventory::item_quantity(id_t asset) const {
    return _items.contains(asset) ? _items.at(asset) : 0;
}

bool db::Inventory::contains_item(id_t asset) const { return _items.contains(asset); }

bool db::Inventory::contains_item(id_t asset, uint64 quantity) const {
    return item_quantity(asset) >= quantity;
}

uint64 db::Inventory::max_capacity() const { return _capacity; }
void db::Inventory::set_max_capacity(uint64 capacity) { _capacity = capacity; }
uint64 db::Inventory::remaining_capacity() const { return _capacity - _occupied; }

db::Inventory& db::Inventory::operator=(const Inventory& other) {
    _items = other._items;
    _capacity = other._capacity;
    _occupied = other._occupied;
    return *this;
}
