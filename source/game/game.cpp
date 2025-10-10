#include "game.h"
#include "common/tempo.h"
#include "input/input.h"
#include "render/render.h"
#include <optional>

// TEMP INCLUDES
#include "common/math/aabb.h"
#include "render/shapes.h"
#include "generate/galaxy.h"
#include "common/random.h"

Game::Game(): _tps(1) { }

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

    // TEMP set camera zoom level
    double scaling = -1;
    double screen_w = _settings.window_x;
    double system_w = 50;
    scaling = 2 * system_w / screen_w;
    _map_camera.set_scaling(scaling);
    // TEMP

    // TEMP set tps to max
    _tps = -1;
    // TEMP

    // Begin game loop
    auto last_tick = std::chrono::steady_clock::now();
    while (_bitflags[bitflag::RUNNING]) {
        // Initialize variables for FPS/TPS management
        auto frame_begin = std::chrono::steady_clock::now();
        std::chrono::nanoseconds frame_time(1000000000 / _settings.fps);
        std::chrono::nanoseconds tick_time(1000000000 / _tps);

        // Handle events
        while (std::optional e = _main_window.pollEvent()) { handle_event(*e); }
        if (!_bitflags[bitflag::RUNNING]) { break; }
        if (_main_window.hasFocus()) { process_state(); }

        // Run simulation
        if (!_bitflags[bitflag::PAUSED]) {
            // Max speed case
            if (_tps == -1) {
                while (tempo::time_since(frame_begin) < frame_time) { _simulation.tick(); }
                last_tick = std::chrono::steady_clock::now();
            // General case
            } else if (tempo::time_since(last_tick) > tick_time) {
                uint32 ticks = std::ceil((double)_tps / _settings.fps);
                for (uint32 tick = 0; tick < ticks; tick++) { _simulation.tick(); }
                last_tick = std::chrono::steady_clock::now();
            }
        }

        // Rendering
        render_background();
        render_map();
        _gui.display();
        _main_window.display();
    }

    // Exit game
    _main_window.close();
    return 0;
}

constexpr void Game::set_tps(uint32 tps) { _tps = std::min<uint32>(1, tps); }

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

void Game::render_map() {
    // THIS ENTIRE FUNCTION WILL NEED TO BE UPDATED IN THE FUTURE
    // Maybe...
    // The map should display the names of stuff marked on the map.
    // So moons, planets, stars, etc need to be labeled
    // And ships too
    // So eventually there must be a way to query the name of an object from inside this function.
    // Also, objects should not be a constant size. They should change size based on the
    // zoom level...

    // Determine culling level
    cull_level level = cull_level::NONE;
    double map_width = _map_camera.bounding_box().width();

    // Cull all moons and planets if the camera spans more than 0.25 LY horizontally
    if (map_width > units::LY_TO_AU / 4) {
        level = cull_level::PLANETS;
    // Cull all moons if the camera spans more than 10 AU horizontally
    } else if (map_width > 10) {
        level = cull_level::MOONS;
    }

    std::vector<move_cmp_ID> to_render = _simulation.query_map(_map_camera.bounding_box());
    zoom_cull(to_render, level);

    for (move_cmp_ID id: to_render) {
        const move_cmp& cmp = _simulation.get_move_component(id);
        vec2 screen_pos = _map_camera.galaxy_to_screen(cmp.position);
        render::draw_circle(_main_window, screen_pos, 1.25, color::WHITE);
    }
}

void Game::zoom_cull(std::vector<move_cmp_ID>& list, cull_level level) const {
    // EVENTUALLY THIS WHOLE FUNCTION NEEDS TO BE REIMPLEMENTED
    // right now it is just hardcoded because in the demo program every
    // system is the solar system and therefore the planet/moon status
    // of a given move ID can be determined based on its index.
    // In the future we will need to use the simulation's query system
    // to check what kind of a object a given move ID represents.

    for (size_t i = 0; i < list.size();) {
        int idx = list[i] % 27;
        bool is_planet = idx == 1 || // mercury
                         idx == 2 || // venus
                         idx == 3 || // earth
                         idx == 5 || // mars
                         idx == 6 || // jupiter
                         idx == 11 || // saturn
                         idx == 19 || // uranus
                         idx == 25; // neptune
        bool is_moon = (!is_planet && idx != 0);

        bool cull = (level == cull_level::PLANETS && (is_planet || is_moon))
                    || (level == cull_level::MOONS && is_moon);
        if (cull) {
            list[i] = list.back();
            list.pop_back();
            continue;
        } else i++;
    }
}

void Game::on_window_close() { _bitflags.set(bitflag::RUNNING, false); }
