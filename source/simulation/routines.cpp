#include "routines.h"
#include "core/math/physics.h"
#include <execution>

// ================================================================================================

void sim::motion_routine(ecs::registry& reg) {
    static auto func = [](ecs::cmp::motion& m) {
        m.apply();
    };

    auto to_move = reg.get_view<ecs::cmp::motion>();
    std::for_each(std::execution::par_unseq, to_move.begin, to_move.end, func);
}

// ================================================================================================

static mat::vec2d find_pos(ecs::cmp::kepler& kep, u64 t) {
    kep.E = phys::eccentric_anomaly(kep.M0 + kep.n * t, kep.e, kep.E);
    return kep.position_from_anomaly(kep.E);
}

void sim::gravity_routine(ecs::registry& reg, u64 t) {

    auto tree_fn = [&](const ecs::cmp::orbit_root& r) {
        const auto& node_r = reg.get_component<ecs::cmp::orbit_node>(r.id);
        const mat::vec2d root_pos = reg.get_component<ecs::cmp::motion>(r.id).pos;

        // First level children (planets)
        for (const ecs::eid p: node_r.children) {
            if (p == ecs::NULL_ENT) { break; }

            auto& node_p = reg.get_component<ecs::cmp::orbit_node>(p);
            auto& mot_p = reg.get_component<ecs::cmp::motion>(p);
            auto& kep_p = reg.get_component<ecs::cmp::kepler>(p);

            const mat::vec2d target_p = root_pos + find_pos(kep_p, t);
            mat::vec2d vel = target_p - mot_p.pos;

            node_p.dv = vel - mot_p.vel;
            mot_p.vel = vel;

            // Second level children (moons)
            for (const ecs::eid m: node_p.children) {
                if (m == ecs::NULL_ENT) { break; }

                auto& node_m = reg.get_component<ecs::cmp::orbit_node>(m);
                auto& mot_m = reg.get_component<ecs::cmp::motion>(m);
                auto& kep_m = reg.get_component<ecs::cmp::kepler>(m);

                const mat::vec2d target_m = target_p + find_pos(kep_m, t);
                vel = target_m - mot_m.pos;

                node_m.dv = vel - mot_m.vel;
                mot_m.vel = vel;
            }
        }
    };

    auto roots = reg.get_const_view<ecs::cmp::orbit_root>();
    std::for_each(std::execution::par, roots.begin, roots.end, tree_fn);

    // TODO: now apply delta-v from gravity to all spacecraft

}

// ================================================================================================
