#ifndef __ROUTINES_H
#define __ROUTINES_H

#include "common/data_structures/slotmap.h"
#include "ecs/registry.h"

namespace sim {

    // Applies velocity to position for all move data
    void move_routine(ecs::registry& registry);

    // Applies delta-v from gravity
    void gravity_routine();

}

#endif
