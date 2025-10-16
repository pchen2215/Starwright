#ifndef __ALL_PROCEDURES_H
#define __ALL_PROCEDURES_H

// Other-directory headers
#include "simulation/context/all.h"
#include "simulation/database/database.h"

/// <summary>
/// ctxproc is a class wrapper around context procedure functions.
/// Context procedures are parallelizable operations designed to run
/// on specially-organized data to optimize the simulation.
/// </summary>
class ctxproc {
public:
    ctxproc() = delete;

    /// <summary>
    /// Runs the move procedure. The move procedure applies
    /// adds the instantaneous velocity vector to the current
    /// position vector of all move components in the provided
    /// context.
    /// </summary>
    /// <param name="context">The context to operate on.</param>
    static void move_procedure(MoveContext& context);

    /// <summary>
    /// Runs the orbit procedure. The orbit procedure applies delta-v
    /// due to gravity to move components of set-orbit bodies in the
    /// provided context.
    /// </summary>
    /// <param name="context">The context to operate on.</param>
    static void orbit_procedure(MoveContext& context);

};

#endif
