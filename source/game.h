#ifndef __GAME_H
#define __GAME_H

#include "gfx/gfx.h"
#include "gui/gui.h"
#include "simulation/core.h"
#include "sys/event.h"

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
        _win(nullptr), _rnd(nullptr), _fps(60), _tps(1) { };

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

    constexpr void set_flag(const flag f, const bool val) { _flags.set(f, val); }
    constexpr void flip_flag(const flag f) { _flags.flip(f); }

    // ==================================================================================
    // OBSERVERS

    bool get_flag(const flag f) const { return _flags[f]; }

    u32 get_fps() const { return _fps; }
    u32 get_tps() const { return _tps; }

    // ==================================================================================
    // SETTINGS

    constexpr void set_tps(const u32 tps) { _tps = std::max<u32>(1, tps); }

private: // =============================================================================

    std::bitset<__FLAG_COUNT> _flags;

    // Graphics
    SDL_Window* _win;
    SDL_Renderer* _rnd;

    // Simulation
    sim::instance _simulation;

    // Event handling
    sys::evt::bus _event_bus;

    // Miscellanous
    u32 _fps;
    u32 _tps;

    // ==================================================================================
    // EVENT SUBSCRIPTION

    void subscribe_to_router();

};

#endif
