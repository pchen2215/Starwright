#include "game.h"
#include "input/input.h"
#include "render/render.h"
#include <chrono>
#include <optional>
#include <thread>

// TEMP INCLUDES
#include "common/math/aabb.h"
#include "render/shapes.h"
#include "generate/galaxy.h"
#include "utils/units.h"
#include "common/random.h"

Game::Game() { }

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

    // Generate background
    game::generate_background(_bg, _settings.window_x, _settings.window_y);

    // Initialize simulation
    _simulation.initialize();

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
        _main_window.setFramerateLimit(_settings.fps);
        input::initialize(_main_window, _map_camera);
        _gui.initialize(_main_window, _simulation);
        _gui.set_dpi_scaling(_settings.dpi_scaling);
    }

    // TEMP
    _map_camera.set_scaling(units::LY_TO_AU / 10);
    sf::Font font("resources/fonts/OutfitMedium.ttf");
    sf::Text text(font);
    text.setCharacterSize(12);
    text.setFillColor(sf::Color::White);
    text.setPosition({ 10, 10 });

    constexpr int SPEED_MAX = 1;
    constexpr std::array<uint64, 1> STEPS_PER_SECOND = { 60 * 24 };
    constexpr int SPEED = SPEED_MAX;

    double scaling = -1;
    double screen_w = _settings.window_x;
    double system_w = 50;
    scaling = 2 * system_w / screen_w;
    _map_camera.set_scaling(scaling);
    //_bitflags.set(bitflag::PAUSED, false);
    _simulation.generate();
    auto begin = std::chrono::steady_clock::now();
    // TEMP

    // Begin game loop
    while (_bitflags[bitflag::RUNNING]) {
        // Handle events
        while (std::optional e = _main_window.pollEvent()) { handle_event(*e); }
        if (!_bitflags[bitflag::RUNNING]) { break; }
        if (_main_window.hasFocus()) { process_state(); }

        // TEMP
        // Run simulation
        if (!_bitflags[bitflag::PAUSED]) {
            if (SPEED == SPEED_MAX) {
                std::chrono::nanoseconds duration(1000000000 / _settings.fps);
                _simulation.run_for(duration);
            } else {
                uint64 steps = STEPS_PER_SECOND[SPEED];
                steps = std::ceil((double)steps / _settings.fps);
                _simulation.run(steps);
            }
        }
        if ((std::chrono::steady_clock::now() - begin).count() >= 3e10) {
            std::cout << _simulation.now().units();
            break;
        }
        // TEMP

        // Rendering
        render_background();
        _simulation.render_map(_main_window, _map_camera);
        _gui.display();
        _main_window.display();
    }

    // Exit game
    _main_window.close();
    return 0;
}

void Game::handle_event(const sf::Event& event) {
    // Check game close event
    if (event.is<sf::Event::Closed>()) { on_window_close(); return; }

    // TEMP
    static bool generated = false;
    if (!generated && input::is_key_press(event, input::key::G)) {
        _simulation.generate();
        generated = true;
    }
    // TEMP

    // Forward event to internal systems
    input::handle_event(event);
    _gui.handle_event(event);

    // Check keybinds
    if (!_gui.textbox_focused() && input::is_key_press(event, input::key::SPACE)) {
        _bitflags.flip(bitflag::PAUSED);
        return;
    }
}

void Game::process_state() {
    vec2 mouse_position = input::get_mouse_position();
    if (_gui.cursor_on_map()) {
        // Camera zoom
        double scroll = input::get_delta_scroll();
        if (scroll != 0.0) {
            scroll /= scroll > 0.0 ? scroll : -scroll;
            scroll *= input::is_key_held(input::key::SHIFT) ? 3.0 : 1.0;
            _map_camera.zoom_preserve_point(0.1 * -scroll, mouse_position);
        }

        // Camera pan
        if (input::is_button_held(input::button::LEFT)) {
            vec2 cursor_pos = _map_camera.screen_to_galaxy(mouse_position);
            vec2 delta = input::get_mouse_down_map() - cursor_pos;
            _map_camera.shift(delta);
        }
    }

    // Clear input state for next frame
    input::reset_delta_scroll();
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

void Game::on_window_close() { _bitflags.set(bitflag::RUNNING, false); }
