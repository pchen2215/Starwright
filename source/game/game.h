#ifndef __GAME_H
#define __GAME_H

#include "defines.h"
#include "database/database.h"
#include "simulation/simulation.h"
#include <SDL3/SDL.h>
#include <bitset>

enum Metaflag {
    DATABASE_NULL = 0,
    SIMULATION_NULL,
    SIMULATION_PAUSED
};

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
    Database _database;
    Simulation _simulation;
    std::bitset<64> _metaflags;

    /* Graphical settings */
    SDL_Window* _game_window;
    SDL_Renderer* _renderer;
    int _frame_rate; // Target fps
    int _frame_time; // Time allocated per frame
    int _window_h;
    int _window_v;
    void update_window_dimensions();

    /* Simulation settings */
    int _simulation_speed; // Target steps per second
    int _steps_per_frame; // Steps allocated per frame

    /* Background ambient stars */
    int _ambient_stars_per_layer;
    std::array<uint8_t, AMBIENT_STAR_LAYERS> _ambient_star_intensity;
    std::array<std::array<vec2, MAX_AMBIENT_STARS / AMBIENT_STAR_LAYERS>, AMBIENT_STAR_LAYERS>
        _ambient_stars;
    void generate_ambient_stars();
    void render_ambient_stars();
};

#endif
