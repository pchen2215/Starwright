#include "game.h"
#include <thread>

// TEMP INCLUDES
#include "utils/spatial/bounding_box.h"
#include "render/shapes.h"
#include "generate/galaxy.h"
#include "utils/units.h"
#include "utils/random.h"

Game::Game():
    _main_window(nullptr), _renderer(nullptr), _gui(nullptr),
    _window_h(0), _window_v(0), _frame_rate(0), _frame_time(0),
    _simulation_speed(0), _steps_per_frame(0),
    _ambient_star_intensity() { }

Game::~Game() {
    assert(_main_window == nullptr);
    assert(_renderer == nullptr);
    assert(_gui == nullptr);
}

bool Game::initialize() {
    // Set default metaflags
    _metaflags.set(Metaflag::RUNNING, true);
    _metaflags.set(Metaflag::FULLSCREEN, false);
    _metaflags.set(Metaflag::PAUSED, true);

    // Set window size and camera default state
    _window_h = 1900;
    _window_v = 1000;
    _map_camera.set_screen_dimensions(_window_h, _window_v);
    _map_camera.set_zoom_level(DBL_MAX);

    // Set frame rate and simulation rate
    set_frame_rate(60);
    set_simulation_speed(6 * 24);

    // Generate background stars
    generate_ambient_stars();
    _ambient_star_intensity[0] = 30;
    for (int i = 1; i < 4; i++) {
        _ambient_star_intensity[i] = _ambient_star_intensity[i - 1] + 25;
    }

    // Generate galaxy and load into move system
    std::vector<ellipse> waves = generate::make_density_waves(generate::GalaxySpin::CLOCKWISE);
    std::vector<vec2> galaxy = generate::make_galaxy(5000 * units::LY_TO_AU, waves);
    for (int i = 0; i < galaxy.size(); i++) { _move_system.add(i, { galaxy[i] }); }

    // Wrap up
    _metaflags.set(Metaflag::INITIALIZED, true);
    return true;
}

int Game::run() {
    assert(_metaflags[Metaflag::INITIALIZED]);
    // Create game window
    _main_window = SDL_CreateWindow("Guidestar: The New Odyssey", _window_h, _window_v,
                                    SDL_WINDOW_BORDERLESS | SDL_WINDOW_RESIZABLE);
    _renderer = SDL_CreateRenderer(_main_window, nullptr);

    // Create GUI
    _gui = new tgui::Gui(_main_window, _renderer); {
        // Set theme
        // TODO

        // Create main window
        auto main_window = tgui::ChildWindow::create("Guidestar: The New Odyssey");
        // Text
        main_window->setTextSize(11);
        main_window->setTitleTextSize(11);
        // Layout
        main_window->setSize("100%", "100%");
        main_window->setTitleButtons(tgui::ChildWindow::TitleButton::Minimize
                                     | tgui::ChildWindow::TitleButton::Maximize
                                     | tgui::ChildWindow::TitleButton::Close);
        main_window->setResizable(false);
        main_window->setPositionLocked(true);
        // Display
        auto main_window_renderer = main_window->getRenderer();
        main_window_renderer->setBorders({ 1, 1, 1, 1 });
        main_window_renderer->setBorderBelowTitleBar(1);
        main_window_renderer->setBackgroundColor(tgui::Color::Transparent);
        // Button callbacks
        main_window->onMinimize(&Game::on_window_minimize, this);
        main_window->onMaximize(&Game::on_window_maximize, this);
        main_window->onClose(&Game::on_window_quit, this);

        // Create main window panel
        auto main_window_panel = tgui::Panel::create();
        // Display
        auto main_window_panel_renderer = main_window_panel->getRenderer();
        main_window_panel_renderer->setBorders({ 0, 0, 0, 0 });
        main_window_panel_renderer->setBackgroundColor(tgui::Color::Transparent);

        // Create topbar (WIP)
        auto topbar = tgui::Tabs::create(); // TODO: consider changing this to a panel since it should probably have different types of widgets in it
        // Layout
        topbar->setSize("100%", 20);
        topbar->setAutoLayout(tgui::AutoLayout::Top);
        // Display
        topbar->getRenderer()->setBorders({ 0, 0, 0, 1 });
        // Make tabs
        for (int i = 0; i < 15; i++) { topbar->add("Tab " + tgui::String(i), false); }

        // Create main panel
        auto main_panel = tgui::Panel::create();
        // Layout
        main_panel->setAutoLayout(tgui::AutoLayout::Fill);
        // Display
        auto main_panel_renderer = main_panel->getRenderer();
        main_panel_renderer->setBorders({ 0, 0, 0, 0 });
        main_panel_renderer->setBackgroundColor(tgui::Color::Transparent);

        // Add widgets to GUI
        main_window_panel->add(topbar, gui::widget::TOPBAR);
        main_window_panel->add(main_panel, gui::widget::MAIN_PANEL);
        if (!_metaflags[Metaflag::FULLSCREEN]) {
            main_window->add(main_window_panel, gui::widget::MAIN_WINDOW_PANEL);
            _gui->add(main_window, gui::widget::MAIN_WINDOW);
        } else _gui->add(main_window_panel, gui::widget::MAIN_WINDOW_PANEL);
    }

    // Begin game loop
    while (_metaflags[Metaflag::RUNNING]) {
        // Mark frame begin time for framerate stabilization
        auto frame_begin = std::chrono::steady_clock::now();
        auto remainder = std::chrono::nanoseconds(_frame_time);

        // Handle events
        SDL_Event event;
        while (SDL_PollEvent(&event)) { _gui->handleEvent(event); capture_state(event); }
        if (!_metaflags[Metaflag::RUNNING]) { break; }
        process_state();

        // Begin rendering
        SDL_SetRenderDrawColor(_renderer, 5, 5, 5, 255);
        SDL_RenderClear(_renderer);
        render_ambient_stars();

        // Draw stars
        SDL_SetRenderDrawColor(_renderer, 255, 255, 255, 255);
        for (gameID id: _move_system.query(_map_camera.bounding_box())) {
            const component::move& move = _move_system.get_component(id);
            vec2 screen_pos = _map_camera.galaxy_to_screen(move.position);
            gfx::render_circle_fill(_renderer, screen_pos, 1);
        }

        // Finish rendering
        _gui->draw();
        SDL_RenderPresent(_renderer);

        // Stabilize framerate
        remainder -= (std::chrono::steady_clock::now() - frame_begin);
        if (remainder.count() > 0) { std::this_thread::sleep_for(remainder); }
    }

    // Exit game
    delete _gui; _gui = nullptr;
    SDL_DestroyRenderer(_renderer); _renderer = nullptr;
    SDL_DestroyWindow(_main_window); _main_window = nullptr;
    return 0;
}

void Game::set_frame_rate(int frame_rate) {
    _frame_rate = frame_rate;
    _frame_time = 1000000000 / _frame_rate;
    // Recalculate steps per frame
    set_simulation_speed(_simulation_speed);
}

void Game::set_simulation_speed(int simulation_speed) {
    _simulation_speed = simulation_speed;
    _steps_per_frame = _simulation_speed / _frame_rate;
}

void Game::generate_ambient_stars() {
    for (int i = 0; i < 4; i++) {
        _ambient_stars[i].clear();
        for (int j = 0; j < ((_window_h / 20) * (_window_v / 20)) / 4; j++) {
            _ambient_stars[i].emplace_back(randf() * _window_h, randf() * _window_v);
        }
    }
}

void Game::render_ambient_stars() {
    for (int i = 0; i < _ambient_stars.size(); i++) {
        uint8_t intensity = _ambient_star_intensity[i];
        SDL_SetRenderDrawColor(_renderer, intensity, intensity, intensity, 255);
        for (const vec2& star: _ambient_stars[i]) {
            gfx::render_circle_fill(_renderer, star, 1);
        }
    }
}

void Game::capture_state(const SDL_Event& e) {
    if (e.type == SDL_EVENT_QUIT) { _metaflags.set(Metaflag::RUNNING, false); return; }
    // Get input state changes
    _input_state.cursor.capture_state(e, _map_camera);
    _input_state.keyboard.capture_state(e);
}

void Game::process_state() {
    const input::Cursor& cursor = _input_state.cursor;
    const input::Keyboard& keyboard = _input_state.keyboard;

    // Process input state
    if (!cursor_on_gui()) {
        // Camera zoom
        if (cursor.scroll() != input::scrolld::NONE) {
            double scroll_multiplier = cursor.scroll() == input::scrolld::UP ? -1.0 : 1.0;
            bool shift = SDL_GetKeyboardState(nullptr)[SDL_Scancode::SDL_SCANCODE_LSHIFT]
                         || SDL_GetKeyboardState(nullptr)[SDL_Scancode::SDL_SCANCODE_RSHIFT];
            scroll_multiplier *= shift ? 2.0 : 1.0;
            _map_camera.zoom_preserve_point(0.1 * scroll_multiplier, cursor.position());
        }

        // Camera pan
        if (!cursor.pressed()) {
            constexpr int PIXEL_PAN = 5;
            vec2 camera_pan = { 0, 0 };
            if (keyboard.pressed(SDLK_W) || keyboard.pressed(SDLK_UP)) {
                camera_pan += { 0, PIXEL_PAN };
            }
            if (keyboard.pressed(SDLK_A) || keyboard.pressed(SDLK_LEFT)) {
                camera_pan += { -PIXEL_PAN, 0 };
            }
            if (keyboard.pressed(SDLK_S) || keyboard.pressed(SDLK_DOWN)) {
                camera_pan += { 0, -PIXEL_PAN };
            }
            if (keyboard.pressed(SDLK_D) || keyboard.pressed(SDLK_RIGHT)) {
                camera_pan += { PIXEL_PAN, 0 };
            }
            if (keyboard.pressed(SDLK_RSHIFT) || keyboard.pressed(SDLK_LSHIFT)) {
                camera_pan *= 2;
            }
            _map_camera.shift(camera_pan * _map_camera.zoom_level());
        } else if (cursor.last_button() == input::Cursor::button::LEFT) {
            vec2 current_position = _map_camera.screen_to_galaxy(cursor.position());
            vec2 offset = cursor.last_pressed().second - current_position;
            _map_camera.shift(offset);
        }
    }

    // State updates for next frame
    _input_state.cursor.reset_scroll();
}

// TODO: obviously this needs to be reworked
bool Game::cursor_on_gui() const { return _input_state.cursor.position().y <= 40; }

void Game::on_window_quit() { _metaflags.set(Metaflag::RUNNING, false); }
void Game::on_window_minimize() { SDL_MinimizeWindow(_main_window); }
void Game::on_window_maximize() {
    // Maximize or restore window
    if (_metaflags[Metaflag::MAXIMIZED]) {
        SDL_RestoreWindow(_main_window);
    } else SDL_MaximizeWindow(_main_window);
    SDL_GetWindowSizeInPixels(_main_window, &_window_h, &_window_v);
    _metaflags.flip(Metaflag::MAXIMIZED);

    // Update camera and background
    _map_camera.set_screen_dimensions(_window_h, _window_v);
    generate_ambient_stars();
}
