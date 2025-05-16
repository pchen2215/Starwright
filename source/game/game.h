#ifndef __GAME_H
#define __GAME_H

#include "database/database.h"
#include "simulation/simulation.h"
#include <chrono>

/// <summary>
/// Class Game is responsible for controlling the graphical user interface and
/// processing user input. 
/// </summary>
class Game {
public:
    Game();

    /// <summary>
    /// Initializes the game.
    /// </summary>
    /// <returns>true if initialization succeeded, false otherwise.</returns>
    bool initialize();

    /// <summary>
    /// Runs the game.
    /// </summary>
    /// <returns>0 if game exited correctly, 1 otherwise.</returns>
    int run();
private:
    Database _database;
    Simulation _simulation;
    bool _null_database;
    bool _null_simulation;

    /* Frame/Simulation rate */
    int _frame_rate; // Target fps
    int _simulation_rate; // Target steps per second
    std::chrono::nanoseconds _frame_time; // Minimum time per frame 
    int _steps_per_frame; // Number of steps to simulate each frame
    bool _paused;

    /// <summary>
    /// Configures the frame rate and simulation rate.
    /// </summary>
    /// <param name="frame_rate">The desired frame rate.</param>
    /// <param name="simulation_rate">The desired simulation rate.</param>
    void set_frame_simulation_rate(int frame_rate, int simulation_rate);
};

#endif
