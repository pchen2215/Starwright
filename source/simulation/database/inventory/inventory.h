#ifndef __INVENTORY_H
#define __INVENTORY_H

namespace db {

    struct inventory {
        u64 capacity = 0;
        u64 occupied = 0;
        std::unordered_map<u32, u64> items; 
    };

}

#endif
