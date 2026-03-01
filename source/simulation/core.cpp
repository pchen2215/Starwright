#include "core.h"
#include "common/constants/simulation_constants.h"

// =======================================================================================

void sim::instance::tick(exl::thread_pool* const tp)  {
    _ticks++;

    // Move system update
    if (_ticks % MOVE_INTERVAL == 0) {
        orbit_routine(_move_pkg, tp);
        move_routine(_move_pkg, tp);
        _loc_tree.update(_move_pkg, tp);
    }
}

// =======================================================================================
