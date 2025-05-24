#ifndef __SIMULATION_H
#define __SIMULATION_H

#include "calendar/calendar.h"
#include "database/database.h"
#include <entt/entity/registry.hpp>

/* REVISIT: these are temporary includes for the dummy simulation */
#include "component/move.h"
#include "render/shapes.h"
#include <SDL3/SDL.h>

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
    /// REVISIT: rendering here is just a quick hack to verify that the orbit
    /// hack is producing proper results, it will need to be removed later
    /// </summary>
    void render(SDL_Renderer* renderer) const {
        double SCALING = 75;
        gfx::render_circle_outline(
            renderer, vec2(1920 * 0.75 / 2, 1080 * 0.75 / 2), 1 * SCALING);
        gfx::render_circle_outline(
            renderer, vec2(1920 * 0.75 / 2, 1080 * 0.75 / 2), 5.2 * SCALING);

        const vec2* position
            = &_registry.get<component::move>(entt::entity(0)).position;
        gfx::render_circle_fill(
            renderer,
            *position * SCALING + vec2(1920 * 0.75 / 2, 1080 * 0.75 / 2), 5);
        position = &_registry.get<component::move>(entt::entity(1)).position;
        gfx::render_circle_fill(
            renderer,
            *position * SCALING + vec2(1920 * 0.75 / 2, 1080 * 0.75 / 2), 5);
        position = &_registry.get<component::move>(entt::entity(2)).position;
        gfx::render_circle_fill(
            renderer,
            *position * SCALING + vec2(1920 * 0.75 / 2, 1080 * 0.75 / 2), 5);
        position = &_registry.get<component::move>(entt::entity(3)).position;
        gfx::render_circle_fill(
            renderer,
            *position * SCALING + vec2(1920 * 0.75 / 2, 1080 * 0.75 / 2), 5);
    }

private:
    // Data representation
    Database& _database;
    entt::registry _registry;

    // Simulation
    calendar::Time _current_time;
};

#endif
