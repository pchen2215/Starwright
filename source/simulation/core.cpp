#include "core.h"
#include "routines.h"
#include "common/constants/simulation_constants.h"

// ==================================================================

void sim::instance::run()  {
    _tick++;

    // Move system update
    if (_tick % MOVE_INTERVAL == 0) {
        move_routine(_registry);
    }
}

// ==================================================================
