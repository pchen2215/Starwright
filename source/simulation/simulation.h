#ifndef __SIMULATION_H
#define __SIMULATION_H

#include "time.h"
#include "move_system/move_system.h"

namespace simulation {

    struct system_list {
        // Simulation time
        time::Moment moment_time;

        // Systems
        MoveSystem move_system;
    };

    /// <summary>
    /// Initializes the simulation.
    /// </summary>
    /// <param name="list">The system list to initialize.</param>
    void initialize(system_list& list);

    /// <summary>
    /// Terminates the simulation.
    /// </summary>
    /// <param name="list">The system list to terminate.</param>
    void terminate(system_list& list);

    /// <summary>
    /// Advances the simulation by the given number of steps.
    /// </summary>
    /// <param name="list">The system list holding the simulation.</param>
    /// <param name="steps">The number of steps to advance by.</param>
    void run(system_list& list, time::unit steps);

}

#endif
