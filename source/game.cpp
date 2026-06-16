#include "game.h"
#include "common/time.h"
#include "sys/in.h"

#define BENCHMARK 1

#if BENCHMARK
#include <fstream>
#endif

// =======================================================================================

bool game::init() {
    // Set default flags
    _flags.set(FLAG_INITIALIZED, false);
    _flags.set(FLAG_RUNNING, true);
    _flags.set(FLAG_PAUSED, true);
    _flags.set(FLAG_MAX_TPS, false);

    // Create window
    _window = gfx::create_rwindow("Starwright", 1600, 900);
    _window.maximize();
    _renderer = _window.create_renderer();

    { // Load GUI color theme
        gui::theme::data theme = gui::theme::load("themes/theme.txt");
        _gui.set_theme(theme);
    }

    // Initialize GUI
    _gui.init(*this, _window, _renderer);
    _gui.set_font("fonts/AtkinsonHyperlegibleMono-Regular.ttf");

    { // Load settings
        config::data settings;
        set_settings(settings);
    }

    // Initialize simulation
    _simulation.init();

    // Make event subscriptions
    subscribe_to_router();

    // Mark game as initialized
    _flags.set(FLAG_INITIALIZED, true);
    return true;
}

// =======================================================================================

void game::run() {
    assert(_flags[FLAG_INITIALIZED]);

    #if BENCHMARK
    _flags.set(FLAG_PAUSED, false);
    _flags.set(FLAG_MAX_TPS, true);
    _simulation.generate_galaxy();
    auto benchmark_start = std::chrono::steady_clock::now();
    #endif

    // Begin game loop
    auto last_tick = std::chrono::steady_clock::now();
    while (_flags[FLAG_RUNNING]) {
        // Initialize variables for FPS/TPS management
        auto frame_begin = std::chrono::steady_clock::now();
        std::chrono::nanoseconds frame_time(1000000000 / _fps);
        std::chrono::nanoseconds tick_time(1000000000 / _tps);

        { // Handle events
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                sys::in::update_state(e);
                _gui.handle_event(*this, e);
                _evt_router.dispatch(e);
            }
        }
        if (!_flags[FLAG_RUNNING]) { break; }

        // Run simulation
        if (!_flags[FLAG_PAUSED]) {
            // Max speed case
            if (_flags[FLAG_MAX_TPS]) {
                while (ns_since(frame_begin) < frame_time) {
                    _simulation.tick();
                }
                last_tick = std::chrono::steady_clock::now();
            // General case
            } else if (ns_since(last_tick) > tick_time) {
                u32 ticks = std::ceil((f64)_tps / _fps);
                for (u32 tick = 0; tick < ticks; tick++) {
                    _simulation.tick();
                }
                last_tick = std::chrono::steady_clock::now();
            }
        }

        // Update GUI
        _gui.update(*this, _view);

        // Rendering
        _renderer.clear(_gui.get_theme()[gui::theme::CMP_BASE_1]);
        _gui.display(_renderer);
        _renderer.display();

        #if BENCHMARK
        if (_view.query_tick() - (MINUTES_IN_YEAR * 3713) >= MINUTES_IN_MONTH[1]) {
            auto elapsed = std::chrono::steady_clock::now() - benchmark_start;
            std::ofstream log("log.txt", std::ios::app);
            log << elapsed.count() << " ns / " << (f64)elapsed.count() / 1'000'000'000 << " s\n";
            _flags.set(FLAG_RUNNING, false);
        }
        #endif

        // Stabilize FPS
        auto frame_time_actual = ns_since(frame_begin);
        if (frame_time_actual < frame_time) {
            SDL_DelayPrecise((frame_time - frame_time_actual).count());
        }
    }

    // Exit game
    gfx::destroy_renderer(_renderer);
    gfx::destroy_rwindow(_window);
}

// =======================================================================================

void game::subscribe_to_router() {
    // Make GUI subscriptions
    _gui.subscribe_to_router(_evt_router);

    // Quit event
    _evt_router.subscribe(SDL_EVENT_QUIT, [&]() {
        set_flag(FLAG_RUNNING, false);
    });

    // Pause event
    _evt_router.subscribe(SDL_EVENT_KEY_DOWN, [&](const SDL_Event& e) {
        if (e.key.scancode == SDL_SCANCODE_SPACE) {
            flip_flag(FLAG_PAUSED);
        }
    });
}

// =======================================================================================
