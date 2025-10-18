#ifndef __INVENTORY_H
#define __INVENTORY_H

// Other-directory headers
#include "simulation/database/asset/asset_database.h"

// TEMP
#include "common/id.h" // since inventory_ID is declared here but it probably shouldnt be
// TEMP

namespace db {

    // TEMP
    using inventory_ID = ID;
    // TEMP

    class Inventory {
    public:
        Inventory() = delete;
        Inventory(const AssetDatabase& asset_db, uint64 capacity = 0);

        /// <summary>
        /// Adds items to the inventory.
        /// </summary>
        /// <param name="asset">The asset type of the item.</param>
        /// <param name="quantity">The amount to add.</param>
        void add_item(asset_ID asset, uint64 quantity);

        /// <summary>
        /// Removes all items of an asset type from the inventory.
        /// </summary>
        /// <param name="asset">The asset type.</param>
        void remove_item(asset_ID asset);

        /// <summary>
        /// Removes items from the inventory.
        /// </summary>
        /// <param name="asset">The asset type of the item.</param>
        /// <param name="quantity">The amount to remove.</param>
        void remove_item(asset_ID asset, uint64 quantity);

        /// <summary>
        /// Checks how much of an asset type is contained in the inventory.
        /// </summary>
        /// <param name="asset">The asset type.</param>
        /// <returns>The amount of the asset contained in the inventory.</returns>
        uint64 item_quantity(asset_ID asset) const;

        /// <summary>
        /// Checks if an asset is contained in the inventory.
        /// </summary>
        /// <param name="asset">The asset type.</param>
        /// <returns>true if the inventory contains any amount of the asset,
        /// else false.</returns>
        bool contains_item(asset_ID asset) const;

        /// <summary>
        /// Checks if at least a certain quantity of an asset is contained in
        /// the inventory.
        /// </summary>
        /// <param name="asset">The asset type.</param>
        /// <param name="quantity">The amount to check.</param>
        /// <returns>true if the inventory contains at least the given amount of
        /// the asset, else false.</returns>
        bool contains_item(asset_ID asset, uint64 quantity) const;

        /// <summary>
        /// Retrieves the maximum capacity of the inventory.
        /// </summary>
        /// <returns>The maximum capacity of the inventory.</returns>
        uint64 max_capacity() const;

        /// <summary>
        /// Setter for maximum capacity.
        /// </summary>
        /// <param name="capacity">The new capacity.</param>
        void set_max_capacity(uint64 capacity);

        /// <summary>
        /// Retrieves the remaining capacity of the inventory.
        /// </summary>
        /// <returns>The remaining capacity of the inventory.</returns>
        uint64 remaining_capacity() const;

        // Assignment operator
        Inventory& operator=(const Inventory& other);

        // TEMP
        void print() const {
            for (const auto& item: _items) {
                const std::string& name = _asset_db[item.first].name;
                std::cout << "Contains " << name << " x" << item.second << "\n";
            }
        }
        // TEMP

    private:
        // Reference to asset module
        const AssetDatabase& _asset_db;

        // Items
        std::unordered_map<asset_ID, uint64> _items;

        // Capacity
        uint64 _capacity;
        uint64 _occupied;
    };

}

#endif
