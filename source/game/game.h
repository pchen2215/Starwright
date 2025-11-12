#ifndef __GAME_H
#define __GAME_H

// Other-directory headers
#include "gfx/gfx.h"
#include "gui/gui.h"
#include "simulation/simulation.h"

// External headers
#include <bitset>

/// <summary>
/// Class Game holds all data relevant to creating and running an instance of the
/// underlying simulation with GUI and user input. It is the highest-level class in
/// the program architecture and encapsulates all non-utility functionality of the
/// program.
/// </summary>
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
    void run();

    /// <summary>
    /// Sets the DPI scaling factor used by the game.
    /// </summary>
    /// <param name="dpi">The DPI scaling factor.</param>
    void set_dpi(float dpi);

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

    // Graphics
    gfx::rwindow _window;
    gfx::renderer _renderer;
    gui::layout _gui;
    gui::Viewport _viewport;

    // Simulation
    simulation _simulation;
    uint32 _tps;

    /// <summary>
    /// Handles an event.
    /// </summary>
    /// <param name="e">The event to handle.</param>
    void handle_event(const SDL_Event& e);

    /// <summary>
    /// Binds callbacks to the game GUI.
    /// </summary>
    void bind_gui();

    // Rendering
    enum class cull_level { NONE = 0, MOONS, PLANETS };
    void render_map();
    void zoom_cull(std::vector<id_t>& list, cull_level level) const;
};

#endif
