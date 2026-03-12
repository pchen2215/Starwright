#include "core.h"
#include "common/constants/simulation_constants.h"

// =======================================================================================

void sim::instance::tick()  {
    _current_tick++;

    // Move system update
    if (_current_tick % MOVE_INTERVAL == 0) {
        // Run move control module
        _move_ctl.run(_move_pkg, _loc_tree, _current_tick);

        // Process move data
        orbit_routine(_move_pkg);
        move_routine(_move_pkg);

        // Update location tree
        _loc_tree.update(_move_pkg);
    }
}

// =======================================================================================
