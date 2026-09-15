#pragma once
#include "engine/ecs/ecs.h"

namespace sim {

    // Commits velocity of all motion components
    void motion_routine(ecs::registry& reg);

    // Applies delta-v from gravity
    void gravity_routine(ecs::registry& reg, u64 t);

}
