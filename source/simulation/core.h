#pragma once

#include "locate_grid.h"
#include "ecs/ecs.h"

#include "generation/galaxy.h"
#include "util/calendar_time.h"

#include "fx.h"

namespace sim {

// ================================================================================================
// sim::state STRUCT DEFINITION

    struct state {

        ecs::registry registry;
        locate_grid loc_grid;
        u64 tick = 0; // minutes since epoch

        state() = default;
        state(const state&) = delete;
        state(state&&) = delete;

        state& operator=(const state&) = delete;
        state& operator=(state&&) = delete;

    };

// ================================================================================================
// RUNTIME FUNCTIONALITY

    // Advances the simulation by one tick
    void step(state& st);

    // Advances the simulation for the specified # of ticks
    inline void step_for(state& st, u64 dt) {
        for (u64 i = 0; i < dt; i++) { step(st); }
    }

    // Advances the simulation until the specific tick
    inline void step_to(state& st, u64 t) {
        while (st.tick < t) { step(st); }
    }

    // TEMP
    inline void generate_galaxy(state& st, int stars) {
        if (st.registry.entity_count() != 0) { return; }

        gen::galaxy_settings settings;
        std::vector<mat::vec2d> systems = gen::generate_stars_pos(settings, { });
        systems.resize(stars);
        systems.emplace_back(0, 0);

        f64 max = 0;
        for (const mat::vec2d& pt: systems) {
            max = std::max(max, mat::magnitude(pt));
        }
        max += units::dist::ly_to_au(1);
        st.loc_grid.init(max * 2, 100);

        for (const mat::vec2d pt: systems) {
            fx::spawn_system spawner;
            spawner.lgrid = &st.loc_grid;
            spawner.pos = pt;
            spawner.exec(st.registry);
        }
    }
    // TEMP

}

// ================================================================================================
