#ifndef __ALL_REQUESTS_H
#define __ALL_REQUESTS_H

// Forward declarations
struct database;

namespace rq {

    /// <summary>
    /// rq::add_item contains data required by the dispatcher
    /// to add an item to an inventory.
    /// </summary>
    struct add_item {
        uint32 where = ID_NULL; // The ID of the inventory to add to
        uint32 what = ID_NULL; // The ID of the asset to add
        uint64 quantity = 0; // The quantity to add
    };

    /// <summary>
    /// Dispatches an add_item request.
    /// </summary>
    /// <param name="dbase">The database to modify.</param>
    /// <param name="req">The request.</param>
    void dispatch(database& dbase, add_item req);

    /// <summary>
    /// rq::remove_item contains data required by the dispatcher
    /// to remove an item from an inventory.
    /// </summary>
    struct remove_item {
        uint32 where = ID_NULL; // The ID of the inventory to remove from
        uint32 what = ID_NULL; // The ID of the asset to remove
        uint64 quantity = 0; // The quantity to remove
    };

    /// <summary>
    /// Dispatches a remove_item request.
    /// </summary>
    /// <param name="dbase">The database to modify.</param>
    /// <param name="req">The request.</param>
    void dispatch(database& dbase, remove_item req);

    /// <summary>
    /// rq::move_item contains data required by the dispatcher
    /// to transfer an item from one inventory to another.
    /// </summary>
    struct move_item {
        uint32 from = ID_NULL; // The ID of the inventory to remove from
        uint32 to = ID_NULL; // The ID of the inventory to add to
        uint32 what = ID_NULL; // The ID of the asset to move
        uint64 quantity = 0; // The quantity to move
    };

    /// <summary>
    /// Dispatches a move_item request.
    /// </summary>
    /// <param name="dbase">The database to modify.</param>
    /// <param name="req">The request.</param>
    void dispatch(database& dbase, move_item req);

}

#endif
