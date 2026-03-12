#include "core.h"
#include "common/constants/simulation_constants.h"

// =======================================================================================

void sim::instance::tick()  {
    _ticks++;

    // Move system update
    if (_ticks % MOVE_INTERVAL == 0) {
        orbit_routine(_move_pkg);
        move_routine(_move_pkg);
        _loc_tree.update(_move_pkg);
    }
}

// =======================================================================================
