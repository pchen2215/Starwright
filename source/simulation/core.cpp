#include "core.h"
#include "routines.h"

// ==================================================================

void sim::instance::run()  {
    _tick++;

    // Move system update
    if (_tick % MOVE_INTERVAL == 0) {
        gravity_routine(_registry);
        move_routine(_registry);
    }
}

// ==================================================================
