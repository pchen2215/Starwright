#include "game.h"
#include "render/render.h"
#include <chrono>
#include <optional>
#include <thread>

// TEMP INCLUDES
#include "utils/spatial/bounding_box.h"
#include "render/shapes.h"
#include "generate/galaxy.h"
#include "utils/units.h"
#include "utils/random.h"

constexpr uint32 MIN_FPS = 10;
constexpr uint32 MAX_FPS = 120;

Game::Game():
    _window_h(0), _window_v(0), _bg_density(0),
    _frame_rate(0), _frame_time(0),
    _simulation_speed(0), _steps_per_frame(0),
    _input(_map_camera) { }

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

    // Generate background
    _bg_density = 0;
    color::rgba bg_color = game::BG_DEFAULT_COLOR;
    _bg = game::generate_background(_window_h, _window_v, _bg_density, bg_color);

    // TEMP - Generate galaxy and load into move system
    std::vector<ellipse> waves = generate::make_density_waves(generate::GalaxySpin::CLOCKWISE);
    std::vector<vec2> galaxy = generate::make_galaxy(5000 * units::LY_TO_AU, waves);
    for (size_t i = 0; i < galaxy.size(); i++) { _move_system.add(i, { galaxy[i] }); }
    // TEMP

    // Wrap up
    _metaflags.set(Metaflag::INITIALIZED, true);
    return true;
}

int Game::run() {
    assert(_metaflags[Metaflag::INITIALIZED]);
    // Create game window and GUI
    {   sf::ContextSettings settings;
        settings.antiAliasingLevel = 4;
        _main_window.create(sf::VideoMode({ _window_h, _window_v }),
                            "Guidestar: The New Odyssey", sf::Style::None,
                            sf::State::Windowed, settings);
        _gui.setWindow(_main_window);
        // Set theme
        _gui.setTextSize(gui::TEXT_SIZE);
        // TODO

        // Create main window
        _gui_hierarchy.main_window = tgui::ChildWindow::create(" Guidestar: The New Odyssey"); {
        // Text
            _gui_hierarchy.main_window->setTitleTextSize(gui::GAME_TITLE_TEXT_SIZE);
            _gui_hierarchy.main_window->setTitleAlignment(tgui::HorizontalAlignment::Left);
        // Layout
            _gui_hierarchy.main_window->setSize("100%", "100%");
            _gui_hierarchy.main_window->setTitleButtons(tgui::ChildWindow::TitleButton::Close);
            _gui_hierarchy.main_window->setResizable(false);
            _gui_hierarchy.main_window->setPositionLocked(true);
        // Display
            auto main_window_renderer = _gui_hierarchy.main_window->getRenderer();
            main_window_renderer->setTitleBarHeight(gui::GAME_TITLE_HEIGHT);
        main_window_renderer->setBorders({ 1, 1, 1, 1 });
        main_window_renderer->setBorderBelowTitleBar(1);
        main_window_renderer->setBackgroundColor(tgui::Color::Transparent);
            // Close button behavior
            _gui_hierarchy.main_window->onClose(&Game::on_window_quit, this);
        }

        // Create main window panel
        _gui_hierarchy.main_window_panel = tgui::Panel::create(); {
        // Display
            auto main_window_panel_renderer = _gui_hierarchy.main_window_panel->getRenderer();
        main_window_panel_renderer->setBorders({ 0, 0, 0, 0 });
        main_window_panel_renderer->setBackgroundColor(tgui::Color::Transparent);
        }

        // Create topbar (WIP)
        _gui_hierarchy.topbar = tgui::Tabs::create(); { // TODO: consider changing this to a panel since it should probably have different types of widgets in it
        // Layout
            _gui_hierarchy.topbar->setSize("100%", gui::WINDOW_TITLE_HEIGHT);
            _gui_hierarchy.topbar->setAutoLayout(tgui::AutoLayout::Top);
        // Display
            _gui_hierarchy.topbar->getRenderer()->setBorders({ 0, 0, 0, 1 });
        // Make tabs
            for (int i = 0; i < 15; i++) { _gui_hierarchy.topbar->add("Tab " + tgui::String(i), false); }
        }

        // Create main panel
        _gui_hierarchy.main_panel = tgui::Panel::create(); {
        // Layout
            _gui_hierarchy.main_panel->setAutoLayout(tgui::AutoLayout::Fill);
        // Display
            auto main_panel_renderer = _gui_hierarchy.main_panel->getRenderer();
        main_panel_renderer->setBorders({ 0, 0, 0, 0 });
        main_panel_renderer->setBackgroundColor(tgui::Color::Transparent);
        }

        // Create map viewport
        _gui_hierarchy.main_viewport = tgui::Panel::create(); {
        // Layout
            _gui_hierarchy.main_viewport->setAutoLayout(tgui::AutoLayout::Fill);
        // Display
            auto main_viewport_renderer = _gui_hierarchy.main_viewport->getRenderer();
            main_viewport_renderer->setBorders({ 0, 0, 0, 0 });
            main_viewport_renderer->setBackgroundColor(tgui::Color::Transparent);
        }

        // Add widgets to GUI
        _gui_hierarchy.main_viewport->add(_console.create());
        _gui_hierarchy.main_panel->add(_gui_hierarchy.main_viewport, gui::widget::MAIN_VIEWPORT);
        _gui_hierarchy.main_window_panel->add(_gui_hierarchy.topbar, gui::widget::TOPBAR);
        _gui_hierarchy.main_window_panel->add(_gui_hierarchy.main_panel, gui::widget::MAIN_PANEL);
        if (!_metaflags[Metaflag::FULLSCREEN]) {
            _gui_hierarchy.main_window->add(_gui_hierarchy.main_window_panel, gui::widget::MAIN_WINDOW_PANEL);
            _gui.add(_gui_hierarchy.main_window, gui::widget::MAIN_WINDOW);
        } else _gui.add(_gui_hierarchy.main_window_panel, gui::widget::MAIN_WINDOW_PANEL);
    }

    // Begin game loop
    while (_metaflags[Metaflag::RUNNING]) {
        // Mark frame begin time for framerate stabilization
        auto frame_begin = std::chrono::steady_clock::now();
        auto remainder = std::chrono::nanoseconds(_frame_time);

        // Handle events
        while (std::optional e = _main_window.pollEvent()) {
            _gui.handleEvent(*e);
            handle_event(*e);
        }
        if (!_metaflags[Metaflag::RUNNING]) { break; }
        if (_main_window.hasFocus()) { process_state(); }

        // Rendering
        render_background();
        render_map();
        _gui.draw();
        _main_window.display();

        // Stabilize framerate
        remainder -= (std::chrono::steady_clock::now() - frame_begin);
        if (remainder.count() > 0) { std::this_thread::sleep_for(remainder); }
    }

    // Exit game
    _main_window.close();
    return 0;
}

void Game::set_frame_rate(uint32 frame_rate) {
    _frame_rate = std::clamp(frame_rate, MIN_FPS, MAX_FPS);
    _frame_time = 1000000000 / _frame_rate;
    // Recalculate steps per frame
    set_simulation_speed(_simulation_speed);
}

void Game::set_simulation_speed(uint32 simulation_speed) {
    _simulation_speed = simulation_speed;
    _steps_per_frame = _simulation_speed / _frame_rate;
}

void Game::handle_event(const sf::Event& event) {
    // Forward event to internal systems
    _console.handle_event(event);
    _input.handle_event(event);

    // Process special events
    if (event.is<sf::Event::Closed>()) { _metaflags.set(Metaflag::RUNNING, false); return; }
    if (const auto* e = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (e->position.y <= gui::GAME_TITLE_HEIGHT && _input.pressed(Input::button::LEFT)) {
            _metaflags.set(Metaflag::MOVING_WINDOW, true);
        }
    }
    if (const auto* e = event.getIf<sf::Event::KeyPressed>()) {
        if (e->scancode == sf::Keyboard::Scancode::Grave) { _console.toggle(); }
    }
}

void Game::process_state() {
    if (!cursor_on_gui()) {
        // Camera zoom
        double scroll = _input.delta_scroll();
        if (scroll != 0.0) {
            scroll /= scroll > 0.0 ? scroll : -scroll;
            scroll *= _input.pressed(Input::key::SHIFT) ? 2.0 : 1.0;
            _map_camera.zoom_preserve_point(0.1 * -scroll, _input.mouse_position());
        }

        // Camera pan
        if (_input.pressed(Input::button::LEFT)) {
            vec2 cursor_pos = _map_camera.screen_to_galaxy(_input.mouse_position());
            vec2 delta = _input.mouse_last_pressed().second - cursor_pos;
            _map_camera.shift(delta);
        }
    }

    // Window movement
    if (_metaflags[Metaflag::MOVING_WINDOW]) {
            if (_input.pressed(Input::button::LEFT)) {
                auto cursor = sf::Mouse::getPosition();
                const vec2& last_pressed = _input.mouse_last_pressed().first;
                sf::Vector2i offset(last_pressed.x, last_pressed.y);
                _main_window.setPosition(cursor - offset);
            } else _metaflags.set(Metaflag::MOVING_WINDOW, false);
        }

    // Clear input state for next frame
    _input.reset_delta_scroll();
}

bool Game::cursor_on_gui() const {
    tgui::Vector2f cursor(_input.mouse_position().x, _input.mouse_position().y);
    return _gui.getWidgetAtPos(cursor, true) != _gui_hierarchy.main_viewport;
}

void Game::render_background() {
    render::clear(_main_window, _bg.color);
    uint8 intensity = 30;
    for (int i = 0; i < game::BG_LAYERS; i++, intensity += 25) {
        for (int j = 0; j < _bg.stars[i].size(); j++) {
            color::rgba c = { intensity, intensity, intensity, 255 };
            render::draw_rect(_main_window, _bg.stars[i][j], 1.25, 1.25, c);
        }
    }
}

void Game::render_map() {
    std::vector<gameID> to_render = _move_system.query(_map_camera.bounding_box());
    for (gameID id: to_render) {
        const component::move& move = _move_system.get_component(id);
        vec2 screen_pos = _map_camera.galaxy_to_screen(move.position);
        if (to_render.size() > 25000) {
            render::draw_rect(_main_window, screen_pos, 1.25, 1.25, color::WHITE);
        } else render::draw_circle(_main_window, screen_pos, 1.25, color::WHITE);
    }
}

void Game::on_window_quit() { _metaflags.set(Metaflag::RUNNING, false); }
