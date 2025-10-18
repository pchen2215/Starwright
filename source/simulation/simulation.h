#ifndef __SIMULATION_H
#define __SIMULATION_H

// Same-directory headers
#include "context/all_contexts.h"
#include "database/database.h"

// Other-directory headers
#include "common/math/aabb.h"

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
    systems.push_back({ 0, 0 });
    for (const vec2& system: systems) { sim.move_ctx.test_generate_node(system); }
    sim.move_ctx.test_generate_node_finish();

    constexpr int NUM_SHIPS = 4000;
    double speed = 1.0 / 1440;
    double delta = 2 * std::numbers::pi / NUM_SHIPS;
    for (int i = 0; i < NUM_SHIPS; i++) {
        vec2 velocity = { std::cos(delta * i), std::sin(delta * i) };
        sim.move_ctx.create_component(vec2(), velocity * speed);
    }
}
// TEMP

// TEMP
inline std::vector<move_cmp_ID> query_map(const simulation& sim, const AABB& bbox) {
    return sim.move_ctx.query(bbox);
}
// TEMP

#endif
