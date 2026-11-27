#ifndef __SIM_SPAWNERS_H
#define __SIM_SPAWNERS_H

#include "core/math/physics.h"
#include "misc_components.h"
#include <entt/entt.hpp>

namespace sim {

    inline entt::entity spawn_planet(entt::registry& reg, const std::string& name,
                                     entt::entity system, entt::entity parent,
                                     f64 eccentricity, f64 semi_major, f32 longitude, f64 mass, f64 r) {
        const entt::entity e = reg.create();

        reg.get<cmp::star_system>(system).bodies.push_back(e);
        for (entt::entity& child: reg.get<cmp::orbit_node>(parent).children) {
            if (child == entt::null) {
                child = e;
                break;
            }
        }

        const cmp::motion par_mot = reg.get<cmp::motion>(parent);
        const f64 par_mass = reg.get<cmp::orbit_node>(parent).mass;

        cmp::kepler kep = kep.construct(eccentricity, semi_major, longitude, 0, par_mass);
        const mat::vec2d pos = par_mot.pos + kep.periapsis();
        const mat::vec2d vel = par_mot.vel + kep.position(MOVE_INTERVAL) - kep.position(0);

        // TEMP - should get current tick from source of truth
        const u64 t = 0;
        kep.E = phys::eccentric_anomaly(kep.M0 + kep.n * t, kep.e);

        reg.emplace<cmp::name>(e, name);
        reg.emplace<cmp::radius>(e, r);
        reg.emplace<cmp::kepler>(e, kep);
        reg.emplace<cmp::motion>(e, pos, vel);

        auto& node = reg.emplace<cmp::orbit_node>(e);
        node.mass = mass;
        node.parent = parent;
        node.r_soi = 0; // TEMP must fill

        return e;
    }

}

#endif
