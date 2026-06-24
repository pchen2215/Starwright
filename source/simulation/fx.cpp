#include "fx.h"
#include "ecs/registry.h"

// ================================================================================================

void sim::fx::spawn_system::exec(ecs::registry& reg) {
    assert(lgrid != nullptr);

    const ecs::eid sys = reg.create_entity();
    reg.emplace_component<ecs::cmp::name>(sys, "Sol system");
    reg.emplace_component<ecs::cmp::stationary>(sys, pos);

    lgrid->insert(sys, pos);
    ecs::cmp::star_system& sys_cmp = reg.emplace_component<ecs::cmp::star_system>(sys);

    // TEMP: currently just makes sol system every time

    const ecs::eid sol = reg.create_entity();
    reg.emplace_component<ecs::cmp::name>(sol, "Sol");
    reg.emplace_component<ecs::cmp::movable>(sol, pos);
    sys_cmp.stars.push_back(sol);

    // TEMP

}

// ================================================================================================
