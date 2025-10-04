#ifndef __MOVEMENT_PROCEDURES_H
#define __MOVEMENT_PROCEDURES_H

// Other-directory headers
#include "simulation/components/move.h"
#include "simulation/context/orbit.h"

namespace proc {

    /// <summary>
    /// Runs the orbit procedure. The orbit procedure applies delta-v
    /// due to gravity to move components using an orbit context.
    /// </summary>
    /// <param name="components">The components.</param>
    /// <param name="context">The context.</param>
    /// <param name="chunks">The indices of orbit context chunks.</param>
    void run_orbit_procedure(std::vector<move_cmp>& components,
                             std::vector<orbit_ctx>& context,
                             const std::vector<size_t>& chunks);

}

#endif
