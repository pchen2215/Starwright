#ifndef __DATABASE_H
#define __DATABASE_H

// Same-directory headers
#include "asset/asset_database.h"
#include "inventory/inventory_database.h"
#include "time/timestamp.h"

// External headers
#include <filesystem>

struct database {
    // Current time
    db::Timestamp time;

    // Data
    db::AssetDatabase assets;
    db::InventoryDatabase inventories;
};

namespace db {

    /// <summary>
    /// Loads data from the file system into a database.
    /// </summary> 
    /// <param name="dbase">The database.</param>
    /// <param name="dir">The directory containing database save data.</param>
    void load(database& dbase, const std::filesystem::path& dir);

    /// <summary>
    /// Saves a database into the file system.
    /// </summary>
    /// <param name="dbase">The database.</param>
    /// <param name="dir">The directory containing database save data.</param>
    void save(const database& dbase, const std::filesystem::path& dir);

}

#endif
