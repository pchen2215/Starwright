#ifndef __GAME_H
#define __GAME_H

#include "background/background.h"
#include "camera/map_camera.h"
#include "gui/gui.h"
#include "input/input.h"

#include "systems/move_system/move_system.h"
#include <bitset>

class Game {
public:
    Game();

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
    void set_frame_rate(uint32 frame_rate);

    /// <summary>
    /// Setter for simulation speed.
    /// </summary>
    /// <param name="simulation_speed">The simulation speed in steps/second.</param>
    void set_simulation_speed(uint32 simulation_speed);

private:
    // Metadata
    enum Metaflag: uint8 {
        _NULL = 0,
        // Backend flags
        INITIALIZED,
        RUNNING,
        // GUI flags
        FULLSCREEN,
        // Simulation flags
        PAUSED,
    };
    std::bitset<64> _metaflags;

    // Game window
    sf::RenderWindow _main_window;
    uint16 _window_h;
    uint16 _window_v;
    // Background
    float _bg_density;
    game::background _bg;

    // GUI
    tgui::Gui _gui;
    gui::hierarchy _gui_hierarchy;
    gui::Console _console;

    // Game speed settings
    uint32 _frame_rate;
    uint32 _frame_time;
    uint32 _simulation_speed;
    uint32 _steps_per_frame;

    // Game systems
    MapCamera _map_camera;
    MoveSystem _move_system;

    // Event/Input handling
    Input _input;
    void handle_event(const sf::Event& event);
    void process_state();

    /// <summary>
    /// Checks if the cursor is on a GUI widget.
    /// </summary>
    /// <returns>true if the cursor is on a GUI widget, else false.</returns>
    bool cursor_on_gui() const;

    // Rendering functions
    void render_background();
    void render_map();

    // GUI callback functions
    void on_window_quit();
};

#endif
