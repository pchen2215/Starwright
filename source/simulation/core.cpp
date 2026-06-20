#include "core.h"
#include "routines.h"

static constexpr i32 MOVE_INTERVAL = 5;

// ==================================================================

void sim::instance::run()  {
    _tick++;

    // Move system update
    if (_tick % MOVE_INTERVAL == 0) {
        move_routine(_registry);
    }
}

// ==================================================================
