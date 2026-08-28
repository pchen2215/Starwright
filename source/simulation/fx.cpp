#include "fx.h"
#include "engine/ecs/registry.h"

#include "spawners.h" // TEMP
#include "engine/sys/cfg.h" // TEMP

// ================================================================================================

void sim::fx::spawn_system::exec(ecs::registry& reg) {
    assert(lgrid != nullptr);

    const ecs::eid sys = reg.create_entity();
    reg.emplace_component<ecs::cmp::name>(sys, "Sol system");
    reg.emplace_component<ecs::cmp::stationary>(sys, pos);

    lgrid->insert(sys, pos);
    ecs::cmp::star_system& sys_cmp = reg.emplace_component<ecs::cmp::star_system>(sys);

    // TEMP: currently just makes sol system every time

    sys::cfg::document loaded = sys::cfg::parse("data/star_systems/sol.cfg");

    std::unordered_map<std::string, ecs::eid> label_to_id;

    for (const sys::cfg::entry& e: loaded.entries) {
        if (e.type() == "focus") {
            const ecs::eid id = reg.create_entity();
            if (!e.label().empty()) { label_to_id[e.label()] = id; }

            if (e.get<bool>("star")) {
                const std::string name = e.get<std::string>("name");
                reg.emplace_component<ecs::cmp::name>(id, name);
                sys_cmp.stars.push_back(id);
            }

            const f64 posx = e.get<f64>("position_x");
            const f64 posy = e.get<f64>("position_y");
            const f64 mass = e.get<f64>("mass");
            const f64 radius = e.get<f64>("radius");
            reg.emplace_component<ecs::cmp::movable>(id).pos = { pos.x + posx, pos.y + posy };
            reg.emplace_component<ecs::cmp::radius>(id, radius);
            reg.emplace_component<ecs::cmp::orbit_root>(id, id);
            auto& node = reg.emplace_component<ecs::cmp::orbit_node>(id);
            node.id = id;
            node.mass = mass;
        }

        if (e.type() == "planet") {
            const std::string name = e.get<std::string>("name");
            const ecs::eid par = label_to_id[e.get<sys::cfg::ref>("parent").label];
            const f64 eccentricity = e.get<f64>("eccentricity");
            const f64 semi_major = e.get<f64>("semi_major");
            const f64 longitude = e.get<f64>("longitude");
            const f64 mass = e.get<f64>("mass");
            const f64 radius = e.get<f64>("radius");
            const ecs::eid id = spawn_planet(reg, name, sys, par, eccentricity, semi_major, longitude, mass, radius);
            if (!e.label().empty()) { label_to_id[e.label()] = id; }
        }
    }

    // TEMP

}

// ================================================================================================
