#ifndef __ALL_PROCEDURES_H
#define __ALL_PROCEDURES_H

// Other-directory headers
#include "simulation/context/all.h"
#include "simulation/database/database.h"

/// <summary>
/// Class proc is a class wrapper around procedure functions. Procedures
/// operate on data organized into contexes to produce the simulation.
/// </summary>
class proc {
public:
    proc() = delete;

    /// <summary>
    /// Runs the move procedure. The move procedure applies
    /// adds the instantaneous velocity vector to the current
    /// position vector of all move components in the provided
    /// context.
    /// </summary>
    /// <param name="context">The context to operate on.</param>
    static void run_move_procedure(MoveContext& context);

    /// <summary>
    /// Runs the orbit procedure. The orbit procedure applies delta-v
    /// due to gravity to move components of set-orbit bodies in the
    /// provided context.
    /// </summary>
    /// <param name="context">The context to operate on.</param>
    static void run_orbit_procedure(MoveContext& context);

};

#endif
