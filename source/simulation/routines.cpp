#include "routines.h"
#include <execution>

// ================================================================================================

void sim::move_routine(ecs::registry& registry) {
    static auto func = [](ecs::cmp::movable& m) {
        m.apply();
    };

    ecs::registry::view<ecs::cmp::movable> data = registry.get_view<ecs::cmp::movable>();
    std::for_each(std::execution::par_unseq, data.begin, data.end, func);
}

// ================================================================================================
