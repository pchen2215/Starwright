#pragma once
#include <entt/entt.hpp>

namespace sim {

    void update_motion(entt::registry& reg);
    void update_gravity(entt::registry& reg, u64 t);

}
