#ifndef __ALL_PROCEDURES_H
#define __ALL_PROCEDURES_H

#include "simulation/context/all.h"
#include "simulation/requests/all_requests.h"
#include "simulation/requests/request_queue.h"
#include <ezlib/thread.h>

/// <summary>
/// ctxproc is a class wrapper around procedure functions. Context
/// procedures are operations that can be used to mutate the state
/// of the simulation.
/// </summary>
class ctxproc {
public:
    ctxproc() = delete;

    /// <summary>
    /// Runs the move procedure. The move procedure adds the
    /// instantaneous velocity vector to the current position vector
    /// for all move data instances in the provided storage.
    /// </summary>
    /// <param name="storage">The storage to operate on.</param>
    /// <param name="tp">A pointer to the thread pool to use, or nullptr
    /// to run on single thread.</param>
    static void move_procedure(ctx::MoveStorage& storage,
                               ez::thread_pool* tp = nullptr);

    /// <summary>
    /// Runs the orbit procedure. The orbit procedure applies delta-v
    /// due to gravity to move data for bodies undertaking a kepler
    /// orbit in the provided move storage.
    /// </summary>
    /// <param name="storage">The storage to operate on.</param>
    /// <param name="tp">A pointer to the thread pool to use, or nullptr
    /// to run on single thread.</param>
    static void orbit_procedure(ctx::MoveStorage& storage,
                                ez::thread_pool* tp = nullptr);

    /*

    /// <summary>
    /// Runs the order match procedure. The order match procedure
    /// processes all pending orders in order queues and attempts to
    /// match them to existing orders of the opposite type. The procedure
    /// will produce a queue of move_item requests for asset transfers as
    /// a result of the matching.
    /// </summary>
    /// <param name="storage">The storage to operate on.</param>
    /// <returns>A queue of item_move requests that resulted from the
    /// order matching.</returns>
    static rq::queue<rq::move_item> order_match_procedure(ctx::OrderStorage& storage);

    */

};

#endif
