#ifndef __SIMULATION_H
#define __SIMULATION_H

// Lower-level headers
#include "context/all_contexts.h"
#include "database/database.h"

// TEMP
#include "generation/galaxy.h"
// TEMP

/// <summary>
/// Simulation holds all state data for the game simulation.
/// </summary>
class Simulation {
    friend class Inspector;
public:
    Simulation() = default;

    /// <summary>
    /// Initializes the simulation.
    /// </summary>
    void initialize();

    /// <summary>
    /// Runs the simulation for one tick.
    /// </summary>
    void tick();

    // TEMP
    void generate_galaxy() {
        static bool generated = false;
        if (generated) { return; }
        generated = true;
        auto density_waves = generation::make_density_waves(generation::GalaxySpin::CLOCKWISE);
        auto systems = generation::create_galaxy(units::ly_to_au(5000), density_waves);
        systems.emplace_back(0, 0);
        for (const vec2& system: systems) { _move_storage.test_generate_node(system); }
        _move_storage.test_generate_node_finish();
    }
    // TEMP

private:
    database _db;
    ctx::MoveStorage _move_storage;
};

#endif
