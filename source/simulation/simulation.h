#ifndef __SIMULATION_H
#define __SIMULATION_H

// Lower-level headers
#include "context/all.h"

// Higher-level headers
#include "statedata/all.h"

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

        random::engine rng;
        gen::galaxy_settings settings;
        std::vector<arcl::vec2d> predef;
        predef.emplace_back(0, 0);
        auto systems = gen::generate_stars_pos(rng, settings, predef);
        for (const arcl::vec2d& pt: predef) { _move_storage.test_generate_node(pt); }
        for (const arcl::vec2d& pt: systems) { _move_storage.test_generate_node(pt); }
        _move_storage.test_generate_node_finish();
    }
    // TEMP

private:
    sd::Timestamp _timestamp;
    ctx::MoveStorage _move_storage;
};

#endif
