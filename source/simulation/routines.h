#ifndef __ROUTINES_H
#define __ROUTINES_H

#include "ecs/ecs.h"

namespace sim {

    // Commits velocity of all movable components
    void move_routine(ecs::registry& reg);

    // Applies delta-v from gravity
    void gravity_routine(ecs::registry& reg, u64 t);

}

#endif
