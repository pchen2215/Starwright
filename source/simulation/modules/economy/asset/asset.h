#ifndef __ASSET_H
#define __ASSET_H

// Same-directory headers
#include "include.h"

struct asset {
    asset_ID id;
    uint64 size;
    // TODO: a way to store any tags an asset might have
};

#endif
