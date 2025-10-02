#ifndef __MOVEMENT_PROCEDURES_H
#define __MOVEMENT_PROCEDURES_H

// Other-directory headers
#include "simulation/components/state/move_state.h"
#include "simulation/components/state/orbit_state.h"

namespace proc {

    /// <summary>
    /// Runs the orbit procedure to apply delta-v due to gravity to
    /// a list of orbit states.
    /// </summary>
    /// <param name="states">The orbit states.</param>
    /// <param name="chunks">A list of the indices of orbit state chunks.</param>
    void run_orbit_procedure(std::vector<comp::orbit_state>& states,
                             const std::vector<size_t>& chunks);

}

#endif
