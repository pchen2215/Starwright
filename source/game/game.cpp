#include "game.h"
#include "common/tempo.h"

// TEMP
int FPS = 60;
// TEMP

Game::Game(): _tps(1) { }

bool Game::initialize() {
    // Set default metaflags
    _bitflags.set(bitflag::INITIALIZED, false);
    _bitflags.set(bitflag::RUNNING, true);
    _bitflags.set(bitflag::PAUSED, true);

    // Create window
    _window = gfx::create_rwindow("Guidestar: The New Odyssey", 1600, 900);
    _renderer = _window.create_renderer();

    // Create GUI and set DPI
    gui::set_theme("resources/themes/dark.txt");
    _gui.create(_window, _renderer);
    _gui.set_font("resources/fonts/AtkinsonHyperlegibleMono-Regular.ttf");
    gui::binder::bind(*this, _gui);
    set_dpi(2.5);

    // Initialize simulation
    _simulation.initialize();

    // Mark game as initialized
    _bitflags.set(bitflag::INITIALIZED, true);
    return true;
}

void Game::run() {
    assert(_bitflags[bitflag::INITIALIZED]);

    // TEMP set tps to max
    _tps = -1;
    // TEMP

    // Begin game loop
    auto last_tick = std::chrono::steady_clock::now();
    while (_bitflags[bitflag::RUNNING]) {
        // Initialize variables for FPS/TPS management
        auto frame_begin = std::chrono::steady_clock::now();
        std::chrono::nanoseconds frame_time(1000000000 / FPS);
        std::chrono::nanoseconds tick_time(1000000000 / _tps);

        // Handle events
        SDL_Event e;
        while (SDL_PollEvent(&e)) { handle_event(e); }
        if (!_bitflags[bitflag::RUNNING]) { break; }

        // Run simulation
        if (!_bitflags[bitflag::PAUSED]) {
            // Max speed case
            if (_tps == -1) {
                while (tempo::time_since(frame_begin) < frame_time) { _simulation.tick(); }
                last_tick = std::chrono::steady_clock::now();
            // General case
            } else if (tempo::time_since(last_tick) > tick_time) {
                uint32 ticks = std::ceil((double)_tps / FPS);
                for (uint32 tick = 0; tick < ticks; tick++) { _simulation.tick(); }
                last_tick = std::chrono::steady_clock::now();
            }
        }

        // Rendering
        // TEMP find a way to access GUI theme properties instead of hardcoding
        _renderer.clear(20, 20, 20, 255); // property: base 1
        // TEMP
        _gui.display(_renderer);
        _renderer.display();

        // Stabilize FPS
        auto frame_time_actual = tempo::time_since(frame_begin);
        if (frame_time_actual < frame_time) {
            SDL_DelayPrecise((frame_time - frame_time_actual).count());
        }
    }

    // Exit game
    gfx::destroy_renderer(_renderer);
    gfx::destroy_rwindow(_window);
}

void Game::set_dpi(float dpi) {
    _renderer.dpi = dpi;

    // Update GUI elements
    _gui.set_dpi(dpi);
}

void Game::set_tps(uint32 tps) { _tps = std::min<uint32>(1, tps); }

void Game::handle_event(const SDL_Event& e) {
    bool consumed = false;

    // TEMP
    static bool g = false;
    // TEMP

    // Pass event to GUI
    consumed = _gui.handle_event(e);

    // Handle unconsumed event
    if (!consumed) switch (e.type) {
        case SDL_EVENT_QUIT:
            _bitflags.set(bitflag::RUNNING, false);
            return;
        case SDL_EVENT_KEY_DOWN: switch (e.key.scancode) {
            // G key press to generate galaxy
            case SDL_SCANCODE_G:
                if (g) { return; }
                g = true;
                generate_galaxy(_simulation);
                return;
            default: return;
        }
    }
}
