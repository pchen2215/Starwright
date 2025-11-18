#ifndef __SIMULATION_H
#define __SIMULATION_H

// Same-directory headers
#include "context/all_contexts.h"
#include "database/database.h"

// Other-directory headers
#include "common/math/aabb.h"

/// <summary>
/// Struct simulation holds all state data for the game simulation.
/// </summary>
struct simulation {
    // Database
    database dbase;

    // Contexts
    MoveContext move_ctx;

    /// <summary>
    /// Initializes the simulation.
    /// </summary>
    void initialize();

    /// <summary>
    /// Runs the simulation for one tick.
    /// </summary>
    void tick();
};

// TEMP
#include "generate/galaxy.h"
inline void generate_galaxy(simulation& sim) {
    auto density_waves = generate::make_density_waves(generate::GalaxySpin::CLOCKWISE);
    auto systems = generate::make_galaxy(5000 * units::LY_TO_AU, density_waves);
    systems.emplace_back(0, 0);
    for (const vec2& system: systems) { sim.move_ctx.test_generate_node(system); }
    sim.move_ctx.test_generate_node_finish();
}
// TEMP

// TEMP
inline std::vector<id_t> query_map(const simulation& sim, const AABB& bbox) {
    return sim.move_ctx.query(bbox);
}
// TEMP

#endif
