#ifndef __GAME_H
#define __GAME_H

// =======================================================================================

#include "config.h"
#include "gfx/gfx.h"
#include "gui/gui.h"
#include "simulation/core.h"
#include "simulation/view.h"
#include "sys/event_router.h"

#include <exl/thread_pool.h>
#include <bitset>

// =======================================================================================
// game CLASS DEFINITION
// =======================================================================================

/// <summary>
/// game holds all data relevant to creating and running an instance of the underlying
/// simulation with GUI and user input. It is the highest-level class in the program
/// architecture and encapsulates all non-utility functionality of the program.
/// </summary>
class game {
private: // ======================================================================
    // PRIVATE MEMBERS

    enum bitflag: u8 {
        FLAG_INITIALIZED,
        FLAG_RUNNING,
        // Simulation flags
        FLAG_PAUSED,
        // Total number of bitflags in enum
        __FLAG_COUNT
    };

    friend class gui::binder;

public: // =======================================================================
    // PUBLIC MEMBERS

    static constexpr u32 TPS_MAX = exl::U32_MAX;

    // ===========================================================================
    // CONSTRUCTORS AND INITIALIZATION

    // Default constructor
    game():
        _view(_simulation), _fps(60), _tps(1) { };

    /// <summary>
    /// Initializes the game. This function should be called exactly once before
    /// running the game.
    /// </summary>
    /// <returns>true if the game was initialized properly, else false.</returns>
    bool init();

    // ===========================================================================
    // RUNTIME FUNCTIONALITY

    /// <summary>
    /// Starts and runs the game.
    /// </summary>
    /// <param name="tp">A pointer to the thread pool to use for processing, or
    /// nullptr to run on single thread.</param>
    void run(exl::thread_pool* const tp = nullptr);

    /// <summary>
    /// Stops the game.
    /// </summary>
    constexpr void stop() {
        _bitflags.set(FLAG_RUNNING, false);
    }

    // ===========================================================================
    // OBSERVERS

    /// <summary>
    /// Checks if the simulation is currently paused.
    /// </summary>
    /// <returns>true if the simulation is currently paused, else false.</returns>
    constexpr bool is_paused() const {
        return _bitflags[FLAG_PAUSED];
    }

    /// <summary>
    /// Returns the config settings.
    /// </summary>
    /// <returns>The config settings.</returns>
    config& settings() {
        return _settings;
    }

    /// <summary>
    /// Returns the config settings.
    /// </summary>
    /// <returns>The config settings.</returns>
    const config& settings() const {
        return _settings;
    }

    /// <summary>
    /// Returns the current target FPS of the game.
    /// </summary>
    /// <returns>The target FPS.</returns>
    constexpr u32 get_fps() const {
        return _fps;
    }

    /// <summary>
    /// Returns the current target TPS of the game.
    /// </summary>
    /// <returns>The target TPS.</returns>
    constexpr u32 get_tps() const {
        return _tps;
    }

    // ===========================================================================
    // SETTINGS

    /// <summary>
    /// Updates the DPI scaling factor used by the game.
    /// </summary>
    void update_dpi() {
        const f32 dpi = SDL_GetWindowDisplayScale(_window.base);
        _renderer.dpi = dpi;
        _gui.set_dpi(dpi);
    }

    /// <summary>
    /// Sets the target simulation speed in ticks per second. If this function is
    /// called to attempt to set the TPS to 0, it will be set to 1 instead.
    /// </summary>
    /// <param name="tps">The target TPS.</param>
    constexpr void set_tps(const u32 tps) {
        _tps = std::max<u32>(1, tps);
    }

private: // ======================================================================
    // PRIVATE MEMBER DATA

    std::bitset<__FLAG_COUNT> _bitflags;
    config _settings;

    // Graphics
    gfx::rwindow _window;
    gfx::renderer _renderer;
    gui::Layout _gui;

    // Simulation
    sim::instance _simulation;
    sim::view _view;

    // Event handling
    sys::evt::router _evt_router;

    // Miscellanous
    u32 _fps;
    u32 _tps;

    // ===========================================================================
    // EVENT SUBSCRIPTION

    /// <summary>
    /// Makes all necessary subscriptions to the event router.
    /// </summary>
    void subscribe_to_router();

};

// =======================================================================================
#endif
