#ifndef __SIMULATION_H
#define __SIMULATION_H

#include "time.h"
#include "move_system/move_system.h"
#include <chrono>

namespace simulation {

    // Speed settings
    enum speed: uint8 { SPEED_1, SPEED_2, SPEED_3, SPEED_4, SPEED_5, SPEED_MAX };
    constexpr std::array<uint64, 5> STEPS_PER_SECOND = { 10, 60, 360, 720, 1440 };

    struct state {
        // Simulation time
        time::Moment moment_time;
        speed speed;

        // Systems
        MoveSystem move_system;
    };

    /// <summary>
    /// Initializes the simulation.
    /// </summary>
    /// <param name="list">The system state to initialize.</param>
    void initialize(state& list);

    /// <summary>
    /// Terminates the simulation.
    /// </summary>
    /// <param name="list">The system state to terminate.</param>
    void terminate(state& list);

    /// <summary>
    /// Advances the simulation by the given number of steps.
    /// </summary>
    /// <param name="list">The system state holding the simulation.</param>
    /// <param name="steps">The number of steps to advance by.</param>
    void run(state& list, uint64 steps);

    /// <summary>
    /// Runs the simulation for a duration of time.
    /// </summary>
    /// <param name="list">The system state holding the simulation.</param>
    /// <param name="duration">The real-world time in nanoseconds
    /// to run the simulation for.</param>
    void run_for(state& list, std::chrono::nanoseconds duration);

}

#endif
