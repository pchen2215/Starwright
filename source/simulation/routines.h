#pragma once
#include "engine/ecs/ecs.h"

namespace sim {

    // Commits velocity of all motion components
    void motion_routine(entt::registry& reg);

    // Applies delta-v from gravity
    void gravity_routine(entt::registry& reg, u64 t);

}
