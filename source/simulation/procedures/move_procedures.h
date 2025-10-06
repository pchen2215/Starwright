#ifndef __MOVE_PROCEDURES_H
#define __MOVE_PROCEDURES_H

// Other-directory headers
#include "simulation/context/move_context.h"
#include "simulation/context/orbit_context.h"

namespace proc {

    /// <summary>
    /// Runs the move procedure. The move procedure applies
    /// adds the instantaneous velocity vector to the current
    /// position vector of all move components in the provided
    /// context.
    /// </summary>
    /// <param name="context"></param>
    void run_move_procedure(move_ctx context);

    /// <summary>
    /// Runs the orbit procedure. The orbit procedure applies delta-v
    /// due to gravity to move components of set-orbit bodies.
    /// </summary>
    /// <param name="context">The context to operate on.</param>
    void run_orbit_procedure(orbit_ctx context);

}

#endif
