#ifndef __ALL_REQUESTS_H
#define __ALL_REQUESTS_H

// Forward declarations
struct database;

namespace rq {

    /// <summary>
    /// Struct rq::add_item contains data required by the dispatcher
    /// to add an item to an inventory.
    /// </summary>
    struct add_item {
        id_t where = ID_NULL; // The ID of the inventory to add to
        id_t what = ID_NULL; // The ID of the asset to add
        uint64 quantity = 0; // The quantity to add
    };

    /// <summary>
    /// Dispatches an add_item request.
    /// </summary>
    /// <param name="dbase">The database to modify.</param>
    /// <param name="req">The request.</param>
    void dispatch(database& dbase, const add_item& req);

    /// <summary>
    /// Struct rq::remove_item contains data required by the dispatcher
    /// to remove an item from an inventory.
    /// </summary>
    struct remove_item {
        id_t where = ID_NULL; // The ID of the inventory to remove from
        id_t what = ID_NULL; // The ID of the asset to remove
        uint64 quantity = 0; // The quantity to remove
    };

    /// <summary>
    /// Dispatches a remove_item request.
    /// </summary>
    /// <param name="dbase">The database to modify.</param>
    /// <param name="req">The request.</param>
    void dispatch(database& dbase, const remove_item& req);

    /// <summary>
    /// Struct rq::move_item contains data required by the dispatcher
    /// to transfer an item from one inventory to another.
    /// </summary>
    struct move_item {
        id_t from = ID_NULL; // The ID of the inventory to remove from
        id_t to = ID_NULL; // The ID of the inventory to add to
        id_t what = ID_NULL; // The ID of the asset to move
        uint64 quantity = 0; // The quantity to move
    };

    /// <summary>
    /// Dispatches a move_item request.
    /// </summary>
    /// <param name="dbase">The database to modify.</param>
    /// <param name="req">The request.</param>
    void dispatch(database& dbase, const move_item& req);

}

#endif
