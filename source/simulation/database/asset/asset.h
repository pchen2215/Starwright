#ifndef __ASSET_H
#define __ASSET_H

// Other-directory headers
#include "common/id.h"

namespace db {

    using asset_ID = ID;
    struct asset {
        std::string name;
        std::string description;
        uint64 size; // volume in m^3
        std::set<std::string> tags; // REVISIT: if there is a speed problem maybe switch to some other data structure
    };

}

#endif
