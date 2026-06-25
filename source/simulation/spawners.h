#ifndef __SIM_SPAWNERS_H
#define __SIM_SPAWNERS_H

#include "ecs/ecs.h"

namespace sim {

    inline ecs::eid spawn_planet(ecs::registry& reg, const std::string& name,
                                 ecs::eid system, ecs::eid parent,
                                 f64 eccentricity, f64 semi_major, f32 longitude, f64 mass, f64 r) {
        const ecs::eid id = reg.create_entity();

        auto& sys = reg.get_component<ecs::cmp::star_system>(system);
        sys.bodies.push_back(id);

        auto& par = reg.get_component<ecs::cmp::orbit_node>(parent);
        for (ecs::eid& child: par.children) {
            if (child == ecs::NULL_ENT) {
                child = id;
                break;
            }
        }

        const auto& par_mov = reg.get_component<ecs::cmp::movable>(parent);
        const ecs::cmp::kepler kep = { eccentricity, semi_major, longitude };
        const mat::vec2d pos = kep.periapsis(par_mov.pos);
        const mat::vec2d vel = par_mov.vel + kep.vel_p(par.mass) * MOVE_INTERVAL;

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
