#include "updates.h"
#include "components.h"
#include "core/math/physics.h"
#include <execution>

// ================================================================================================

void sim::update_motion(entt::registry& reg) {
    auto& s = reg.storage<cmp::motion>();
    std::for_each(std::execution::par_unseq, s.begin(), s.end(), [](cmp::motion& m) {
        m.apply();
    });
}

// ================================================================================================

static mat::vec2d find_pos(cmp::kepler& kep, u64 t) {
    kep.E = phys::eccentric_anomaly(kep.M0 + kep.n * t, kep.e, kep.E);
    return kep.position_from_anomaly(kep.E);
}

void sim::update_gravity(entt::registry& reg, u64 t) {

    auto roots = reg.view<cmp::orbit_root>();
    auto single_tree_update = [&reg, t](entt::entity e) {
        auto [node, mot] = reg.get<cmp::orbit_node, cmp::motion>(e);

        // First level children (planets)
        for (const entt::entity p : node.children) {
            if (p == entt::null) { break; }

            auto& node_p = reg.get<cmp::orbit_node>(p);
            auto& mot_p = reg.get<cmp::motion>(p);
            auto& kep_p = reg.get<cmp::kepler>(p);

            const mat::vec2d target_p = mot.pos + find_pos(kep_p, t);
            mat::vec2d vel = target_p - mot_p.pos;

            node_p.dv = vel - mot_p.vel;
            mot_p.vel = vel;

            // Second level children (moons)
            for (const entt::entity m : node_p.children) {
                if (m == entt::null) { break; }

                auto& node_m = reg.get<cmp::orbit_node>(m);
                auto& mot_m = reg.get<cmp::motion>(m);
                auto& kep_m = reg.get<cmp::kepler>(m);

                const mat::vec2d target_m = target_p + find_pos(kep_m, t);
                vel = target_m - mot_m.pos;

                node_m.dv = vel - mot_m.vel;
                mot_m.vel = vel;
            }
        }

    };

    std::for_each(std::execution::par, roots.begin(), roots.end(), single_tree_update);

}

// ================================================================================================
