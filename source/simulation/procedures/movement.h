#ifndef __MOVEMENT_PROCEDURES_H
#define __MOVEMENT_PROCEDURES_H

// Other-directory headers
#include "simulation/components/state/move_state.h"
#include "simulation/components/state/orbit_state.h"

namespace proc {

    /// <summary>
    /// A procedure to resolve delta-v caused by gravity for all orbit states
    /// in the simulation.
    /// </summary>
    void orbit_procedure(std::vector<comp::orbit_state>& states,
                         size_t begin, size_t end);

    /// <summary>
    /// A procedure to resolve delta-v caused by gravity for all orbit states
    /// in the simulation.
    /// </summary>
    void orbit_procedure(std::vector<comp::move_state>& move_states,
                         std::vector<comp::orbit_state2>& orbit_states,
                         size_t begin, size_t end);

}

#endif
