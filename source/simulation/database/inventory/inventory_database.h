#ifndef __INVENTORY_DATABASE_H
#define __INVENTORY_DATABASE_H

// Same-directory headers
#include "inventory.h"

// Other-directory headers
#include "common/data_structures/index_map.h"

namespace db {

    class InventoryDatabase {
    public:
        InventoryDatabase() = default;

        /// <summary>
        /// Creates a new inventory.
        /// </summary>
        /// <param name="capacity">The capacity of the inventory.</param>
        /// <returns>The ID of the new inventory.</returns>
        id_t make_inventory(uint64 capacity);

        /// <summary>
        /// Destroys an inventory and all its contained items.
        /// </summary>
        /// <param name="id">The ID of the inventory.</param>
        void destroy_inventory(id_t id);

        /// <summary>
        /// Retrieves an inventory from the database.
        /// </summary>
        /// <param name="id">The ID of the inventory.</param>
        /// <returns>The inventory.</returns>
        inventory& get_inventory(id_t id);

        /// <summary>
        /// Retrieves an inventory from the database.
        /// </summary>
        /// <param name="id">The ID of the inventory.</param>
        /// <returns>The inventory.</returns>
        const inventory& get_inventory(id_t id) const;

    private:
        ds::index_map<id_t, inventory> _inventories;
    };

}

#endif
