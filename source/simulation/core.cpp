#include "core.h"
#include "routines.h"

// ================================================================================================

void sim::instance::run()  {
    _tick++;

    if (_tick % MOVE_INTERVAL == 0) {
        gravity_routine(_registry, _tick);
        move_routine(_registry);
    }
}

// ================================================================================================
