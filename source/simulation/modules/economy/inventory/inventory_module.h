#ifndef __INVENTORY_MODULE_H
#define __INVENTORY_MODULE_H

// Same-directory headers
#include "inventory.h"

// Other-directory headers
#include "common/data_structures/index_map.h"
#include "simulation/database/database.h"

class InventoryModule {
public:
    InventoryModule();

    /// <summary>
    /// Initializes the inventory module.
    /// </summary>
    /// <param name="asset_db"The asset database to use.</param>
    void initialize(const db::AssetDatabase& asset_db);

    /// <summary>
    /// Creates an inventory.
    /// </summary>
    /// <returns>The ID of the new inventory.</returns>
    inventory_ID create_inventory();

    /// <summary>
    /// Destroys an inventory. All items in the inventory will
    /// also be lost.
    /// </summary>
    /// <param name="id">The ID of the inventory.</param>
    void destroy_inventory(inventory_ID id);

    /// <summary>
    /// Retrieves an inventory from the module.
    /// </summary>
    /// <param name="id">The ID of the inventory.</param>
    /// <returns>The inventory.</returns>
    Inventory& get_inventory(inventory_ID id);

    /// <summary>
    /// Retrieves an inventory from the module.
    /// </summary>
    /// <param name="id">The ID of the inventory.</param>
    /// <returns>The inventory.</returns>
    const Inventory& get_inventory(inventory_ID id) const;

private:
    // Reference to asset module
    const db::AssetDatabase* _asset_db;

    // Inventories
    ds::index_map<inventory_ID, Inventory> _inventories;
};

#endif
