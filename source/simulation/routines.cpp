#include "routines.h"
#include <execution>

// ================================================================================================

void sim::move_routine(ecs::registry& registry) {
    static auto func = [](ecs::cmp::move& m) {
        m.apply();
    };

    ecs::registry::view<ecs::cmp::move> data = registry.get_view<ecs::cmp::move>();
    std::for_each(std::execution::par, data.begin, data.end, func);
}

// ================================================================================================
