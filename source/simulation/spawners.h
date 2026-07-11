#ifndef __SIM_SPAWNERS_H
#define __SIM_SPAWNERS_H

#include "core/math/physics.h"
#include "engine/ecs/ecs.h"

namespace sim {

    inline ecs::eid spawn_planet(ecs::registry& reg, const std::string& name,
                                 ecs::eid system, ecs::eid parent,
                                 f64 eccentricity, f64 semi_major, f32 longitude, f64 mass, f64 r) {
        const ecs::eid id = reg.create_entity();

        reg.get_component<ecs::cmp::star_system>(system).bodies.push_back(id);
        for (ecs::eid& child: reg.get_component<ecs::cmp::orbit_node>(parent).children) {
            if (child == ecs::NULL_ENT) {
                child = id;
                break;
            }
        }

        const ecs::cmp::movable par_mov = reg.get_component<ecs::cmp::movable>(parent);
        const f64 par_mass = reg.get_component<ecs::cmp::orbit_node>(parent).mass;

        ecs::cmp::kepler kep = kep.construct(eccentricity, semi_major, longitude, 0, par_mass);
        const mat::vec2d pos = par_mov.pos + kep.periapsis();
        const mat::vec2d vel = par_mov.vel + kep.position(MOVE_INTERVAL) - kep.position(0);

        // TEMP - should get current tick from source of truth
        const u64 t = 0;
        kep.E = phys::eccentric_anomaly(kep.M0 + kep.n * t, kep.e);

        reg.emplace_component<ecs::cmp::name>(id, name);
        reg.emplace_component<ecs::cmp::radius>(id, r);
        reg.insert_component(id, kep);
        reg.emplace_component<ecs::cmp::movable>(id, pos, vel);

        auto& node = reg.emplace_component<ecs::cmp::orbit_node>(id);
        node.id = id;
        node.mass = mass;
        node.parent = parent;
        node.r_soi = 0; // TEMP must fill

        return id;
    }

}

#endif
