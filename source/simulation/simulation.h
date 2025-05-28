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
        double SCALING = 75;
        gfx::render_circle_outline(renderer, vec2(1920 * 0.75 / 2, 1080 * 0.75 / 2), 1 * SCALING);
        gfx::render_circle_outline(renderer, vec2(1920 * 0.75 / 2, 1080 * 0.75 / 2), 5.2 * SCALING);

        vec2 position = _move_system.move_trees()[0].get(0).position;
        gfx::render_circle_fill(renderer, position * SCALING + vec2(1920 * 0.75 / 2, 1080 * 0.75 / 2), 5);
        position = _move_system.move_trees()[0].get(1).position;
        gfx::render_circle_fill(renderer, position * SCALING + vec2(1920 * 0.75 / 2, 1080 * 0.75 / 2), 5);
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
