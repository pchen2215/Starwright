#ifndef __SIMULATION_H
#define __SIMULATION_H

#include "context/all.h"
#include "statedata/all.h"
#include <ezlib/thread_pool.h>

// TEMP
#include <ezlib/random.h>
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
    /// <param name="tp">A pointer to the thread pool to use for processing, or
    /// nullptr if all processing should be done on single thread.</param>
    void tick(ez::thread_pool* tp);

    // TEMP
    void generate_galaxy() {
        static bool generated = false;
        if (generated) { return; }
        generated = true;

        ez::random_engine rng;
        gen::galaxy_settings settings;
        std::vector<ez::vec2d> predef;
        predef.emplace_back(0, 0);
        auto systems = gen::generate_stars_pos(rng, settings, predef);
        for (const ez::vec2d& pt: predef) { _move_storage.test_generate_node(pt); }
        for (const ez::vec2d& pt: systems) { _move_storage.test_generate_node(pt); }
        _move_storage.test_generate_node_finish();
    }
    // TEMP

private:
    sd::Timestamp _timestamp;
    ctx::MoveStorage _move_storage;
};

#endif
