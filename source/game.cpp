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
    _window = gfx::create_rwindow("Starwright", 1760, 990);
    _window.maximize();
    _renderer = _window.create_renderer();

    // Load GUI color theme
    gui::theme theme = gui::load_theme("resources/themes/theme.txt");
    gui::apply_theme(theme);
    _gui.set_theme(theme);

    // Create GUI
    _gui.create(_window, _renderer);
    _gui.set_font("resources/fonts/AtkinsonHyperlegibleMono-Regular.ttf");
    gui::binder::bind(*this, _gui);
    update_dpi();

    // Initialize simulation
    _simulation.initialize();
    _inspector.attach(_simulation);

    // Subscribe events
    subscribe_events();
    _gui.subscribe_events(_dispatcher);

    // Mark game as initialized
    _bitflags.set(bitflag::INITIALIZED, true);
    return true;
}

void Game::run() {
    assert(_bitflags[bitflag::INITIALIZED]);

    // Begin game loop
    auto last_tick = std::chrono::steady_clock::now();
    while (_bitflags[bitflag::RUNNING]) {
        // Initialize variables for FPS/TPS management
        auto frame_begin = std::chrono::steady_clock::now();
        std::chrono::nanoseconds frame_time(1000000000 / _fps);
        std::chrono::nanoseconds tick_time(1000000000 / _tps);

        // Handle events
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            ev::state::update(e);
            _gui.handle_event(e);
            _dispatcher.process(e);
        }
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
        _gui.update(*this, _inspector);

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

void Game::update_dpi() {
    float dpi = SDL_GetWindowDisplayScale(_window.base);
    _renderer.dpi = dpi;
    _gui.set_dpi(dpi);
}

bool Game::is_paused() const { return _bitflags[bitflag::PAUSED]; }
uint32 Game::get_tps() const { return _tps; }
void Game::set_tps(uint32 tps) { _tps = std::max<uint32>(1, tps); }

void Game::subscribe_events() {
    // Quit event
    std::function vfunc = [&]() { stop(); };
    _dispatcher.subscribe(SDL_EVENT_QUIT, vfunc);

    // DPI change event
    vfunc = [&]() { update_dpi(); };
    _dispatcher.subscribe(SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED, vfunc);

    // Pause event
    std::function efunc = [&](const SDL_Event& e) {
        if (e.key.scancode == SDL_SCANCODE_SPACE) {
            _bitflags.flip(bitflag::PAUSED);
        }
    };
    _dispatcher.subscribe(SDL_EVENT_KEY_DOWN, efunc);
}
