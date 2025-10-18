#ifndef __ALL_REQUESTS_H
#define __ALL_REQUESTS_H

namespace rq {

    struct add_item {
        id_t where = ID_NULL; // The ID of the inventory to add to
        id_t what = ID_NULL; // The ID of the asset to add
        uint64 quantity = 0; // The quantity to add
    };

    struct remove_item {
        id_t where = ID_NULL; // The ID of the inventory to remove from
        id_t what = ID_NULL; // The ID of the asset to remove
        uint64 quantity = 0; // The quantity to remove
    };

    struct move_item {
        id_t from = ID_NULL; // The ID of the inventory to remove from
        id_t to = ID_NULL; // The ID of the inventory to add to
        id_t what = ID_NULL; // The ID of the asset to move
        uint64 quantity = 0; // The quantity to move
    };

}

#endif
