#ifndef __SIMULATE_MOVEMENT_H
#define __SIMULATE_MOVEMENT_H

#include "../orbit_tree/orbit_tree.h"

namespace simulate {

    /// <summary>
    /// Processes all delta-v due to gravity in the simulation.
    /// </summary>
    /// <param name="ot">The simulation's OrbitTree vector.</param>
    void orbit_update(std::vector<OrbitTree>& ot);

}

#endif
