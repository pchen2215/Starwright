#include "simulation/requests/all_requests.h"
#include "simulation/database/database.h"

/// <summary>
/// Adds an item to an inventory.
/// </summary>
/// <param name="inv">The inventory.</param>
/// <param name="asset">The asset ID.</param>
/// <param name="quantity">The quantity to add.</param>
/// <param name="cap">The capacity taken up by the item.</param>
static void inventory_add(db::inventory& inv, id_t asset, uint64 quantity, uint64 cap);

/// <summary>
/// Removes an item from an inventory.
/// </summary>
/// <param name="inv">The inventory.</param>
/// <param name="asset">The asset ID.</param>
/// <param name="quantity">The quantity to remove.</param>
/// <param name="cap">The capacity taken up by the item.</param>
static void inventory_remove(db::inventory& inv, id_t asset, uint64 quantity, uint64 cap);

void rq::dispatch(database& dbase, const add_item& req) {
    assert(req.where != ID_NULL && req.what != ID_NULL);

    // Load data
    db::inventory& inv = dbase.inventories.get_inventory(req.where);
    const db::asset& asset = dbase.assets.get_asset(req.what);

    // Modify inventory
    inventory_add(inv, req.what, req.quantity, req.quantity * asset.size);
}

void rq::dispatch(database& dbase, const remove_item& req) {
    assert(req.where != ID_NULL && req.what != ID_NULL);

    // Load data
    db::inventory& inv = dbase.inventories.get_inventory(req.where);
    const db::asset& asset = dbase.assets.get_asset(req.what);

    // Modify inventory
    inventory_remove(inv, req.what, req.quantity, req.quantity * asset.size);
}

void rq::dispatch(database& dbase, const move_item& req) {
    assert(req.from != ID_NULL && req.to != ID_NULL && req.what != ID_NULL);

    // Load data
    db::inventory& inv_from = dbase.inventories.get_inventory(req.from);
    db::inventory& inv_to = dbase.inventories.get_inventory(req.to);
    const db::asset& asset = dbase.assets.get_asset(req.what);

    // Modify inventories
    uint64 cap = req.quantity * asset.size;
    inventory_remove(inv_from, req.what, req.quantity, cap);
    inventory_add(inv_from, req.what, req.quantity, cap);
}

void inventory_add(db::inventory& inv, id_t asset, uint64 quantity, uint64 cap) {
    // Update capacity
    inv.occupied += cap;
    assert(inv.occupied <= inv.capacity);

    // Update item
    inv.items[asset] += quantity;
}

void inventory_remove(db::inventory& inv, id_t asset, uint64 quantity, uint64 cap) {
    // Update capacity
    assert(cap <= inv.occupied);
    inv.occupied -= cap;

    // Update item
    assert(quantity <= inv.items.at(asset));
    inv.items[asset] -= quantity;
    if (inv.items[asset] == 0) { inv.items.erase(asset); }
}
