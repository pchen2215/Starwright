#ifndef __SIMULATION_H
#define __SIMULATION_H

#include "database/database.h"
#include "component/include.h"
#include "utils/time.h"
#include <entt/entity/registry.hpp>

#include <SDL3/SDL.h>
#include "render/shapes.h"

class Simulation {
public:
    Simulation() = delete;
    Simulation(Database& database);

    /// <summary>
    /// Initializes the simulation.
    /// The attached database must be loaded to initialize properly.
    /// Otherwise the simulation will not have data to run on.
    /// </summary>
    void initialize();

    /// <summary>
    /// Advances the simulation by one minute.
    /// </summary>
    void step();

    /// <summary>
    /// TEMPORARY FUNCTION - RENDERING RESPONSIBILITY SHOULD NOT BE IN CLASS SIMULATION
    /// </summary>
    void render(SDL_Renderer* renderer) const {

        gfx::render_circle_outline(renderer, 500, 500, 200);
        gfx::render_circle_outline(renderer, 500, 500, 500);
        for (auto [entity, move] : _registry.view<MoveComponent>().each()) {
            gfx::render_circle_fill(renderer, move.pos, 5);
        }

    }

private:
    Database& _database;
    entt::registry _registry;

    Time _current_time; // in minutes since 00:00:00 on January 1, 3107
};

#endif
