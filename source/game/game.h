#ifndef __GAME_H
#define __GAME_H

// Same-directory headers
#include "camera/camera.h"
#include "commands/commands.h"
#include "game_window.h"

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

    /// <summary>
    /// Sets the DPI scaling factor used by the game.
    /// </summary>
    /// <param name="dpi">The DPI scaling factor.</param>
    void set_dpi(double dpi);

    /// <summary>
    /// Setter for simulation speed in ticks per second.
    /// </summary>
    /// <param name="tps">The number of simulation ticks to run per second.</param>
    void set_tps(uint32 tps);

private:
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
    GameWindow _window;
    gui::GUI _gui;

    // Simulation
    simulation _simulation;
    Camera _camera;
    uint32 _tps;
    cmd::queue _cmd_queue;

    // Event/Input handling
    void handle_event(const sf::Event& event);
    void process_state();

    // Rendering
    enum class cull_level { NONE = 0, MOONS, PLANETS };
    void render_map();
    void zoom_cull(std::vector<id_t>& list, cull_level level) const;

    // GUI callback functions
    void on_window_close();
};

#endif
