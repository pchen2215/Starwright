#include "routines.h"
#include <execution>

// ================================================================================================

void sim::move_routine(ds::slotmap<cmp::move>& registry) {
    static auto func = [](cmp::move& m) {
        m.apply();
    };
    std::for_each(std::execution::par, registry.begin(), registry.end(), func);
}

// ================================================================================================
