#ifndef __GAME_H
#define __GAME_H

#include "config.h"
#include "gfx/gfx.h"
#include "gui/gui.h"
#include "simulation/core.h"
#include "sys/event_router.h"

#include <bitset>

// ================================================================================================
// game CLASS DEFINITION

class game {
public: // ==============================================================================

    enum flag: u8 {
        FLAG_INITIALIZED,
        FLAG_RUNNING,

        FLAG_PAUSED,
        FLAG_MAX_TPS,

        __FLAG_COUNT // total # of flags in enum
    };

    // ==================================================================================

    game():
        _fps(60), _tps(1) { };

    bool init();

    // ==================================================================================
    // RUNTIME FUNCTIONALITY

    void run();

    // TEMP
    void generate_galaxy() {
        _simulation.generate_galaxy();
    }
    // TEMP

    // ==================================================================================
    // MODIFIERS

    constexpr void set_flag(const flag f, const bool val) {
        _flags.set(f, val);
    }

    constexpr void flip_flag(const flag f) {
        _flags.flip(f);
    }

    constexpr void set_config(const config::data& s) {
        if (_config.dpi != s.dpi) {
            set_dpi(s.dpi);
        }

        // Update settings
        _config = s;
    }

    // ==================================================================================
    // OBSERVERS

    bool get_flag(const flag f) const { return _flags[f]; }
    const config::data& get_config() const { return _config; }

    u32 get_fps() const { return _fps; }
    u32 get_tps() const { return _tps; }

    // ==================================================================================
    // CONFIG

    void set_dpi(const f32 dpi) { _renderer.dpi = dpi; }
    constexpr void set_tps(const u32 tps) { _tps = std::max<u32>(1, tps); }

private: // =============================================================================

    std::bitset<__FLAG_COUNT> _flags;
    config::data _config;

    // Graphics
    SDL_Window* _win;
    gfx::renderer _renderer;

    // Simulation
    sim::instance _simulation;

    // Event handling
    sys::evt::router _evt_router;

    // Miscellanous
    u32 _fps;
    u32 _tps;

    // ==================================================================================
    // EVENT SUBSCRIPTION

    void subscribe_to_router();

};

#endif
