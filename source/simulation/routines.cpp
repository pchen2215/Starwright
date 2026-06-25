#include "routines.h"
#include "common/math/physics.h"
#include <execution>

// ================================================================================================

void sim::move_routine(ecs::registry& reg) {
    static auto func = [](ecs::cmp::movable& m) {
        m.apply();
    };

    auto movables = reg.get_view<ecs::cmp::movable>();
    std::for_each(std::execution::par_unseq, movables.begin, movables.end, func);
}

// ================================================================================================

void sim::gravity_routine(ecs::registry& reg) {
    auto tree_fn = [&](const ecs::cmp::orbit_root& r) {
        const auto& node_r = reg.get_component<ecs::cmp::orbit_node>(r.id);
        const auto& move_r = reg.get_component<ecs::cmp::movable>(r.id);

        // First level children (planets)
        for (const ecs::eid p: node_r.children) {
            if (p == ecs::NULL_ENT) { break; }

            auto& node_p = reg.get_component<ecs::cmp::orbit_node>(p);
            auto& move_p = reg.get_component<ecs::cmp::movable>(p);

            mat::vec2d offset = move_p.pos - move_r.pos;
            mat::vec2d grav = MOVE_INTERVAL2 * phys::grav_accel(node_r.mass, offset);
            node_p.dv = grav;
            move_p.vel += node_p.dv;

            // Second level children (moons)
            for (const ecs::eid m: node_p.children) {
                if (m == ecs::NULL_ENT) { break; }

                auto& node_m = reg.get_component<ecs::cmp::orbit_node>(m);
                auto& move_m = reg.get_component<ecs::cmp::movable>(m);

                offset = move_m.pos - move_p.pos;
                grav = MOVE_INTERVAL2 * phys::grav_accel(node_p.mass, offset);
                node_m.dv = node_p.dv + grav;
                move_m.vel += node_m.dv;
            }
        }
    };

    auto roots = reg.get_const_view<ecs::cmp::orbit_root>();
    std::for_each(std::execution::par, roots.begin, roots.end, tree_fn);

    // TODO: now apply delta-v from gravity to all spacecraft

}

// ================================================================================================
