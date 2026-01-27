#ifndef __INVENTORY_DATABASE_H
#define __INVENTORY_DATABASE_H

// Lower-level headers
#include "inventory.h"

// Higher-level headers
#include "common/data_structures/slot_map.h"

namespace db {

    class InventoryDatabase {
    public:
        InventoryDatabase() = default;

        /// <summary>
        /// Loads the inventory database from a file.
        /// </summary>
        /// <param name="file">The file.</param>
        void load(const std::string& file);

        /// <summary>
        /// Saves the inventory database to a file.
        /// </summary>
        /// <param name="file">The file.</param>
        void save(const std::string& file) const;

        /// <summary>
        /// Creates a new inventory.
        /// </summary>
        /// <param name="capacity">The capacity of the inventory.</param>
        /// <returns>The ID of the new inventory.</returns>
        uint32 make_inventory(uint64 capacity);

        /// <summary>
        /// Destroys an inventory and all its contained items.
        /// </summary>
        /// <param name="id">The ID of the inventory.</param>
        void destroy_inventory(uint32 id);

        /// <summary>
        /// Retrieves an inventory from the database.
        /// </summary>
        /// <param name="id">The ID of the inventory.</param>
        /// <returns>The inventory.</returns>
        inventory& get_inventory(uint32 id);

        /// <summary>
        /// Retrieves an inventory from the database.
        /// </summary>
        /// <param name="id">The ID of the inventory.</param>
        /// <returns>The inventory.</returns>
        const inventory& get_inventory(uint32 id) const;

    private:
        ds::slot_map<inventory> _inventories;
    };

}

#endif
