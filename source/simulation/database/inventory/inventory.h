#ifndef __INVENTORY_H
#define __INVENTORY_H

namespace db {

    struct inventory {
        uint64 capacity = 0;
        uint64 occupied = 0;
        std::unordered_map<id_t, uint64> items; 
    };

}

#endif
