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

Game::Game():
    _bg_density(0),
    _simulation_speed(0), _steps_per_frame(0),
    _input(_map_camera) { }

bool Game::initialize() {
    // Set default metaflags
    _bitflags.set(bitflag::RUNNING, true);
    _bitflags.set(bitflag::FULLSCREEN, false);
    _bitflags.set(bitflag::PAUSED, true);

    // Load settings
    if (_settings.set_file("settings.txt")) {
        _settings.load();
    } else _settings.save();

    // Set window size and camera default state
    _map_camera.set_screen_dimensions(_settings.window_x, _settings.window_y);
    _map_camera.set_scaling(DBL_MAX);

    // Set simulation speed
    set_simulation_speed(6 * 24);

    // Generate background
    _bg_density = 0;
    color::rgba bg_color = game::BG_DEFAULT_COLOR;
    _bg = game::generate_background(_settings.window_x, _settings.window_y,
                                    _bg_density, bg_color);

    // TEMP - Generate galaxy and load into move system
    std::vector<ellipse> waves = generate::make_density_waves(generate::GalaxySpin::CLOCKWISE);
    std::vector<vec2> galaxy = generate::make_galaxy(5000 * units::LY_TO_AU, waves);
    for (size_t i = 0; i < galaxy.size(); i++) { _move_system.test_generate_node(galaxy[i]); }
    // TEMP

    // Wrap up
    _bitflags.set(bitflag::INITIALIZED, true);
    return true;
}

int Game::run() {
    assert(_bitflags[bitflag::INITIALIZED]);
    // Create game window and GUI
    {   sf::ContextSettings settings;
        settings.antiAliasingLevel = 4;
        _main_window.create(sf::VideoMode({ _settings.window_x, _settings.window_y }),
                            "Guidestar: The New Odyssey",
                            sf::Style::None, sf::State::Windowed, settings);
        _gui.initialize(_main_window);
        _gui.set_dpi_scaling(_settings.dpi_scaling);
    }

    _map_camera.set_scaling(units::LY_TO_AU / 10);
    _bitflags.set(bitflag::PAUSED, true);

    // Begin game loop
    while (_bitflags[bitflag::RUNNING]) {
        // Mark frame begin time for framerate stabilization
        auto frame_begin = std::chrono::steady_clock::now();
        auto remainder = _settings.frame_time();

        // Handle events
        while (std::optional e = _main_window.pollEvent()) { handle_event(*e); }
        if (!_bitflags[bitflag::RUNNING]) { break; }
        if (_main_window.hasFocus()) { process_state(); }

        // Run simulation
        if (!_bitflags[bitflag::PAUSED]) {
            for (int i = 0; i < _steps_per_frame; i++) { _move_system.run(); }
        }

        // Rendering
        render_background();
        render_map();
        _gui.render();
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
    _settings.set_frame_rate(frame_rate);
    // Recalculate steps per frame
    set_simulation_speed(_simulation_speed);
}

void Game::set_simulation_speed(uint32 simulation_speed) {
    _simulation_speed = simulation_speed;
    _steps_per_frame = _simulation_speed / _settings.frame_rate();
}

void Game::handle_event(const sf::Event& event) {
    // Process special events
    if (event.is<sf::Event::Closed>()) { _bitflags.set(bitflag::RUNNING, false); return; }
    if (const auto* e = event.getIf<sf::Event::KeyPressed>()) {
        if (e->scancode == sf::Keyboard::Scancode::Space) { _bitflags.flip(bitflag::PAUSED); return; }
    }

    // Forward event to internal systems
    _gui.handle_event(event);
    _input.handle_event(event);
}

void Game::process_state() {
    if (_gui.cursor_on_viewport(_input.mouse_position())) {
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

    // Clear input state for next frame
    _input.reset_delta_scroll();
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

void Game::on_window_close() { _bitflags.set(bitflag::RUNNING, false); }
