#ifndef __GAME_H
#define __GAME_H

#include <chrono>

class Game {
public:
    Game() { set_frame_rate(60); set_simulation_speed(6 * 24); }

    // WIP
    bool initialize() { return true; }

    /// <summary>
    /// Starts and runs the game.
    /// </summary>
    /// <returns>0 if the game exited properly, 1 otherwise.</returns>
    int run();

    /// <summary>
    /// Setter for frame rate.
    /// </summary>
    /// <param name="frame_rate">The frame rate in frames/second.</param>
    void set_frame_rate(int frame_rate);

    /// <summary>
    /// Setter for simulation speed.
    /// </summary>
    /// <param name="simulation_speed">The simulation speed in steps/second.</param>
    void set_simulation_speed(int simulation_speed);

private:
    // Game speed settings
    int _frame_rate;
    int _frame_time;
    int _simulation_speed;
    int _steps_per_frame;
};

#endif
