#ifndef __SIMULATION_H
#define __SIMULATION_H

// Same-directory headers
#include "calendar.h"
#include "move_system/move_system.h"

// External headers
#include <chrono>

class Simulation {
public:
    Simulation() = default;

    /// <summary>
    /// Initializes the simulation.
    /// </summary>
    void initialize();

    /// <summary>
    /// Terminates the simulation.
    /// </summary>
    void terminate();

    /// <summary>
    /// Runs the simulation for the given number of steps.
    /// </summary>
    /// <param name="steps">The number of steps to run.</param>
    void run(uint64 steps);

    /// <summary>
    /// Runs the simulation for the given duration of time.
    /// </summary>
    /// <param name="duration">The number of nanoseconds to run for.</param>
    void run_for(std::chrono::nanoseconds duration);

    /// <summary>
    /// Retrieves the current moment in the simulation.
    /// </summary>
    /// <returns>The moment.</returns>
    const calendar::Moment& get_moment() const;

private:
    calendar::Moment _moment;
    MoveSystem _move_system;
};

#endif
