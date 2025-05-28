#ifndef __SIMULATION_H
#define __SIMULATION_H

#include "calendar/calendar.h"
#include "entity/entity.h"
#include "database/database.h"

// Simulation modules
#include "system/move/move.h"

// Temp
#include <SDL3/SDL.h>
#include "render/shapes.h"

/// <summary>
/// Class Simulation holds all computation systems and
/// runtime data necessary to simulate changes to database state.
/// </summary>
class Simulation {
public:
    Simulation() = delete;
    Simulation(const Simulation& s) = default;
    Simulation(Database& database);

    /// <summary>
    /// Initializes the simulation.
    /// The attached database must be loaded to initialize properly.
    /// Otherwise the simulation will not have data to run on.
    /// </summary>
    void initialize();

    /// <summary>
    /// Advances the simulation by the simulation interval.
    /// </summary>
    void step();

    /// <summary>
    /// Retrieves the current simulation time.
    /// </summary>
    /// <returns>The simulation time.</returns>
    const calendar::Time& time() const;

    /// <summary>
    /// REVISIT: rendering here is just a quick hack to verify that the orbit hack is producing proper results, it will need to be removed later
    /// </summary>
    void render(SDL_Renderer* renderer) const {
        double SCALING = 600;
        vec2 star_pos = _move_system.move_trees()[0].get(0).position;
        vec2 planet_pos = _move_system.move_trees()[0].get(3).position;
        vec2 moon_pos = _move_system.move_trees()[0].get(9).position;

        gfx::render_circle_outline(renderer, star_pos * SCALING + vec2(1920 / 2, 1080 / 2), SCALING);
        gfx::render_circle_fill(renderer, star_pos * SCALING + vec2(1920 / 2, 1080 / 2), 5);
        gfx::render_circle_fill(renderer, planet_pos * SCALING + vec2(1920 / 2, 1080 / 2), 5);
        gfx::render_circle_fill(renderer, moon_pos * SCALING + vec2(1920 / 2, 1080 / 2), 5);
    }

private:
    // Representation
    Database& _database;
    EntityCreator _entity_creator;
    calendar::Time _current_time;

    // Systems
    MoveSystem _move_system;
};

#endif
