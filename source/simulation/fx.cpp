#include "fx.h"
#include "engine/ecs/ecs.h"

#include "spawners.h" // TEMP
#include "engine/sys/cfg.h" // TEMP

// ================================================================================================

void sim::fx::spawn_system::exec(entt::registry& reg) {
    assert(lgrid != nullptr);

    const entt::entity sys = reg.create();
    reg.emplace<cmp::name>(sys, "Sol system");
    reg.emplace<cmp::motion>(sys, pos);

    lgrid->insert(sys, pos);
    auto& sys_cmp = reg.emplace<cmp::star_system>(sys);

    // TEMP: currently just makes sol system every time

    sys::cfg::document loaded = sys::cfg::parse("data/star_systems/sol.cfg");

    std::unordered_map<std::string, entt::entity> label_to_id;

    for (const sys::cfg::entry& e: loaded.entries) {
        if (e.type() == "focus") {
            const entt::entity id = reg.create();
            if (!e.label().empty()) { label_to_id[e.label()] = id; }

            if (e.get<bool>("star")) {
                const std::string name = e.get<std::string>("name");
                reg.emplace<cmp::name>(id, name);
                sys_cmp.stars.push_back(id);
            }

            const f64 posx = e.get<f64>("position_x");
            const f64 posy = e.get<f64>("position_y");
            const f64 mass = e.get<f64>("mass");
            const f64 radius = e.get<f64>("radius");
            reg.emplace<cmp::motion>(id).pos = { pos.x + posx, pos.y + posy };
            reg.emplace<cmp::radius>(id, radius);
            reg.emplace<cmp::orbit_root>(id, id);
            auto& node = reg.emplace<cmp::orbit_node>(id);
            node.id = id;
            node.mass = mass;
        }

        if (e.type() == "planet") {
            const std::string name = e.get<std::string>("name");
            const entt::entity par = label_to_id[e.get<sys::cfg::ref>("parent").label];
            const f64 eccentricity = e.get<f64>("eccentricity");
            const f64 semi_major = e.get<f64>("semi_major");
            const f64 longitude = e.get<f64>("longitude");
            const f64 mass = e.get<f64>("mass");
            const f64 radius = e.get<f64>("radius");
            const entt::entity id = spawn_planet(reg, name, sys, par, eccentricity, semi_major, longitude, mass, radius);
            if (!e.label().empty()) { label_to_id[e.label()] = id; }
        }
    }

    // TEMP

}

// ================================================================================================
