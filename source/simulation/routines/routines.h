#ifndef __ROUTINES_H
#define __ROUTINES_H

#include "common/data_structures/slotmap.h"
#include "simulation/ecs/ecs.h"

namespace sim {

    // Applies velocity to position for all move data
    void move_routine(ds::slotmap<cmp::move>& registry);

    // Applies delta-v from gravity
    void gravity_routine();

}

#endif
