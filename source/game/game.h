#ifndef __GAME_H
#define __GAME_H

// Same-directory headers
#include "background/background.h"
#include "camera/camera.h"
#include "settings.h"

// Other-directory headers
#include "gui/gui.h"
#include "simulation/simulation.h"

// External headers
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

private:
    GameSettings _settings;
    enum bitflag: uint8 {
        INITIALIZED,
        RUNNING,
        // GUI flags
        FULLSCREEN,
        // Simulation flags
        PAUSED,
    };
    std::bitset<64> _bitflags;

    // Game window
    sf::RenderWindow _main_window;
    gui::GUI _gui;
    game::background _bg;

    // Simulation
    Simulation _simulation;
    Camera _map_camera;

    // Event/Input handling
    void handle_event(const sf::Event& event);
    void process_state();

    // Rendering functions
    void render_background();
    void render_map();

    // GUI callback functions
    void on_window_close();
};

#endif
