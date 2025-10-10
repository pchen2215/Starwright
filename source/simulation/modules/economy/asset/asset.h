#ifndef __ASSET_H
#define __ASSET_H

// Other-directory headers
#include "common/id.h"

using asset_ID = ID;
struct asset {
    std::string name;
    uint64 size;
    // TODO: a way to store any tags an asset might have
};

#endif
