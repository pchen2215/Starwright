#ifndef __DATABASE_H
#define __DATABASE_H

// Same-directory headers
#include "asset/asset_database.h"
#include "inventory/inventory_database.h"
#include "time/timestamp.h"

struct database {
    // Current time
    db::Timestamp time;

    // Data
    db::AssetDatabase assets;
};

#endif
