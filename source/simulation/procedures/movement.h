#ifndef __MOVEMENT_PROCEDURES_H
#define __MOVEMENT_PROCEDURES_H

// Same-directory headers
#include "context/orbit_context.h"

// Other-directory headers
#include "simulation/components/move_component.h"

namespace proc {

    /// <summary>
    /// Runs the orbit procedure. The orbit procedure applies delta-v
    /// due to gravity to move components using an orbit context.
    /// </summary>
    /// <param name="components">The components.</param>
    /// <param name="context">The context.</param>
    /// <param name="chunks">The indices of orbit context chunks.</param>
    void run_orbit_procedure(std::vector<move_component>& components,
                             std::vector<ctx::orbit_context>& context,
                             const std::vector<size_t>& chunks);

}

#endif
