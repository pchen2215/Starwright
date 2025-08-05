#include "inventory.h"

Inventory::Inventory(const AssetModule& asset_module, uint64 capacity):
    _asset_module(asset_module), _capacity(capacity), _occupied(0) { }

void Inventory::add_item(asset_ID asset, uint64 quantity) {
    _occupied += _asset_module.get_asset(asset).size * quantity;
    assert(_occupied <= _capacity);
    _items[asset] += quantity;
}

void Inventory::remove_item(asset_ID asset) {
    _occupied -= _asset_module.get_asset(asset).size * item_quantity(asset);
    _items.erase(asset);
}

void Inventory::remove_item(asset_ID asset, uint64 quantity) {
    assert(quantity <= _items[asset]);
    _occupied -= _asset_module.get_asset(asset).size * quantity;
    _items[asset] -= quantity;
}

uint64 Inventory::item_quantity(asset_ID asset) const {
    return _items.contains(asset) ? _items.at(asset) : 0;
}

bool Inventory::contains_item(asset_ID asset) const { return _items.contains(asset); }

bool Inventory::contains_item(asset_ID asset, uint64 quantity) const {
    return item_quantity(asset) >= quantity;
}

uint64 Inventory::max_capacity() const { return _capacity; }
void Inventory::set_max_capacity(uint64 capacity) { _capacity = capacity; }
uint64 Inventory::remaining_capacity() const { return _capacity - _occupied; }

Inventory& Inventory::operator=(const Inventory& other) {
    _items = other._items;
    _capacity = other._capacity;
    _occupied = other._occupied;
    return *this;
}
