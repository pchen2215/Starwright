#ifndef __GAME_H
#define __GAME_H

// Lower-level headers
#include "event/dispatcher.h"
#include "gfx/gfx.h"
#include "gui/gui.h"
#include "inspector/inspector.h"
#include "simulation/simulation.h"

// External headers
#include <ezlib/thread.h>
#include <bitset>

/// <summary>
/// Game holds all data relevant to creating and running an instance of the underlying
/// simulation with GUI and user input. It is the highest-level class in the program
/// architecture and encapsulates all non-utility functionality of the program.
/// </summary>
class Game {
    friend class gui::binder;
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
    /// <param name="tp">A pointer to the thread pool to use for processing, or
    /// nullptr to run on single thread.</param>
    void run(ez::thread_pool* tp = nullptr);

    /// <summary>
    /// Stops the game.
    /// </summary>
    void stop();

    /// <summary>
    /// Updates the DPI scaling factor used by the game.
    /// </summary>
    void update_dpi();

    /// <summary>
    /// Checks if the simulation is currently paused.
    /// </summary>
    /// <returns>true if the simulation is currently paused, else false.</returns>
    bool is_paused() const;

    /// <summary>
    /// Retrieves the simulation speed in ticks per second.
    /// </summary>
    /// <returns>The simulation speed in ticks per second.</returns>
    u32 get_tps() const;

    /// <summary>
    /// Setter for simulation speed in ticks per second.
    /// </summary>
    /// <param name="tps">The number of simulation ticks to run per second.</param>
    void set_tps(u32 tps);

private:
    enum bitflag: u8 {
        INITIALIZED,
        RUNNING,
        // Simulation flags
        PAUSED,
        // Total number of bitflags in enum
        __COUNT
    };
    std::bitset<bitflag::__COUNT> _bitflags;

    // Graphics
    gfx::rwindow _window;
    gfx::renderer _renderer;
    gui::Layout _gui;

    // Simulation
    Simulation _simulation;
    Inspector _inspector;

    // Event handling
    ev::Dispatcher _dispatcher;

    // Miscellanous
    u32 _fps;
    u32 _tps;

    /// <summary>
    /// Adds all subscribers to the event dispatcher.
    /// </summary>
    void subscribe_events();
};

#endif
