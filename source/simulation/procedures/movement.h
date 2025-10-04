#ifndef __MOVEMENT_PROCEDURES_H
#define __MOVEMENT_PROCEDURES_H

// Other-directory headers
#include "simulation/components/move_component.h"
#include "simulation/components/orbit_component.h"

namespace proc {

    /// <summary>
    /// Runs the orbit procedure to apply delta-v due to gravity to
    /// a list of orbit states.
    /// </summary>
    /// <param name="states">The orbit states.</param>
    /// <param name="chunks">A list of the indices of orbit state chunks.</param>
    void run_orbit_procedure(std::vector<orbit_component>& states,
                             const std::vector<size_t>& chunks);

}

#endif
