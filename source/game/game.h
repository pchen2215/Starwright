#ifndef __GAME_H
#define __GAME_H

#include "camera/map_camera.h"
#include "gui/gui.h"

#include "systems/move_system/move_system.h"
#include <bitset>
#include <chrono>

class Game {
public:
    Game();
    ~Game();

    /// <summary>
    /// Initializes the game. This function should be called exactly once before
    /// running the game.
    /// </summary>
    /// <returns>true if the game was initialized properly, else false.</returns>
    bool initialize();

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
    // Metadata
    enum Metaflag {
        _NULL = 0,
        // Backend flags
        INITIALIZED,
        RUNNING,
        // GUI flags
        MAXIMIZED,
        FULLSCREEN,
        // Simulation flags
        PAUSED,
    };
    std::bitset<64> _metaflags;

    // Game window
    SDL_Window* _main_window;
    SDL_Renderer* _renderer;
    tgui::Gui* _gui;
    int _window_h;
    int _window_v;

    // Game speed settings
    int _frame_rate;
    int _frame_time;
    int _simulation_speed;
    int _steps_per_frame;

    // Game systems
    MapCamera _map_camera;
    MoveSystem _move_system;

    // Background ambient stars
    std::array<std::vector<vec2>, 4> _ambient_stars;
    std::array<uint8_t, 4> _ambient_star_intensity;
    void generate_ambient_stars();
    void render_ambient_stars();

    // Event/Input handling
    struct input_state {
        vec2 cursor_position;
    };
    input_state _input_state;
    void handle_event(const SDL_Event& e);

    /// <summary>
    /// Checks if the cursor is on a GUI widget.
    /// </summary>
    /// <returns>true if the cursor is on a GUI widget, else false.</returns>
    bool cursor_on_gui() const;

    // GUI callback functions
    void on_window_quit();
    void on_window_minimize();
    void on_window_maximize();
};

#endif
