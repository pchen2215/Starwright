#ifndef __MOVE_PROCEDURE_H
#define __MOVE_PROCEDURE_H

// Other-directory headers
#include "simulation/context/move_context.h"

namespace proc {

    /// <summary>
    /// Runs the move procedure. The move procedure applies
    /// adds the instantaneous velocity vector to the current
    /// position vector of all move components in the provided
    /// context.
    /// </summary>
    /// <param name="context"></param>
    void run_move_procedure(move_ctx context);

}

#endif
