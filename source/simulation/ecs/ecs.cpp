#include "ecs.h"

// ================================================================================================

void ecs::init() {
    // Create all component registries
    std::apply([this](auto... args) {
        using T = decltype(args);
        ((_registries[cmp::id<T>] = new registry<T>), ...);
    }, cmp::type_list());
}

// ================================================================================================
