#ifndef __MOVEMENT_PROCEDURES_H
#define __MOVEMENT_PROCEDURES_H

// Other-directory headers
#include "simulation/context/orbit_context.h"

namespace proc {

    /// <summary>
    /// Runs the orbit procedure. The orbit procedure applies delta-v
    /// due to gravity to move components of set-orbit bodies.
    /// </summary>
    /// <param name="context">The context to operate on.</param>
    void run_orbit_procedure(orbit_ctx context);

}

#endif
