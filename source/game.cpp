#include "game.h"
#include "common/tempo.h"
#include "event/state.h"

Game::Game(): _fps(60), _tps(1) { }

bool Game::initialize() {
    // Set default metaflags
    _bitflags.set(bitflag::INITIALIZED, false);
    _bitflags.set(bitflag::RUNNING, true);
    _bitflags.set(bitflag::PAUSED, true);

    // Create window
    _window = gfx::create_rwindow("Starwright", 1600, 900);
    _renderer = _window.create_renderer();

    // Load GUI color theme
    gui::theme theme = gui::load_theme("resources/themes/theme.txt");
    gui::apply_theme(theme);
    _gui.set_theme(theme);

    // Create GUI
    _gui.create(_window, _renderer);
    _gui.set_font("resources/fonts/AtkinsonHyperlegibleMono-Regular.ttf");
    gui::binder::bind(*this, _gui);
    set_dpi(SDL_GetWindowDisplayScale(_window.base));

    // Initialize simulation
    _simulation.initialize();
    _inspector.attach(_simulation);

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
        std::chrono::nanoseconds frame_time(1000000000 / _fps);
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
                uint32 ticks = std::ceil((double)_tps / _fps);
                for (uint32 tick = 0; tick < ticks; tick++) { _simulation.tick(); }
                last_tick = std::chrono::steady_clock::now();
            }
        }

        // Update GUI
        _gui.update(_inspector);

        // Rendering
        _renderer.clear(_gui.get_theme().base_1);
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

void Game::stop() { _bitflags.set(bitflag::RUNNING, false); }

void Game::set_dpi(float dpi) {
    _renderer.dpi = dpi;
    _gui.set_dpi(dpi);
}

void Game::set_tps(uint32 tps) { _tps = std::max<uint32>(1, tps); }

void Game::handle_event(const SDL_Event& e) {
    ev::state::update(e);

    // Pass event to GUI
    bool consumed = _gui.handle_event(e);

    // Handle unconsumed event
    if (!consumed) switch (e.type) {
        // Quit application
        case SDL_EVENT_QUIT:
            stop();
            return;
        // DPI change event
        case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
            set_dpi(SDL_GetWindowDisplayScale(_window.base));
            return;
        // Keybinds
        case SDL_EVENT_KEY_DOWN: switch (e.key.scancode) {
            // Simulation pause toggle
            case SDL_SCANCODE_SPACE:
                _bitflags.flip(bitflag::PAUSED);
                return;
            default: return;
        }
        default: return;
    }
}
