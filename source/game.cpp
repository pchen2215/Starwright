#include "game.h"
#include "common/tempo.h"
#include "sys/in.h"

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
        settings.dpi = 2.5; // TEMP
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

    // Begin game loop
    auto last_tick = std::chrono::steady_clock::now();
    while (_flags[FLAG_RUNNING]) {
        // Initialize variables for FPS/TPS management
        const u32 fps = _settings.fps;
        const auto frame_begin = std::chrono::steady_clock::now();
        const std::chrono::nanoseconds frame_time(1'000'000'000 / fps);
        const std::chrono::nanoseconds tick_time(1'000'000'000 / _tps);

        { // Handle events
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                sys::in::update_state(e);
                _gui.handle_event(e);
                _evt_router.dispatch(e);
            }
        }
        if (!_flags[FLAG_RUNNING]) { break; }

        // Run simulation
        if (!_flags[FLAG_PAUSED]) {
            // Max speed case
            if (_flags[FLAG_MAX_TPS]) {
                while (tempo::time_since(frame_begin) < frame_time) {
                    _simulation.tick();
                }
                last_tick = std::chrono::steady_clock::now();
            // General case
            } else if (tempo::time_since(last_tick) > tick_time) {
                const u32 ticks = std::ceil((f64)_tps / fps);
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

        // Stabilize FPS
        const std::chrono::nanoseconds frame_time_actual = tempo::time_since(frame_begin);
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
