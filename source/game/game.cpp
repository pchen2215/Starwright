#include "game.h"
#include "commands/commands.h"
#include "common/tempo.h"
#include "gfx/gfx.h"
#include "input/input.h"
#include <optional>

// TEMP
#include "common/math/aabb.h"
int FPS = 60;
// TEMP

Game::Game(): _camera(_window), _tps(1) { }

bool Game::initialize() {
    // Set default metaflags
    _bitflags.set(bitflag::INITIALIZED, false);
    _bitflags.set(bitflag::RUNNING, true);
    _bitflags.set(bitflag::FULLSCREEN, false);
    _bitflags.set(bitflag::PAUSED, true);

    // Load settings
    // if (_settings.set_file("settings.txt")) {
    //     _settings.load();
    // } else _settings.save();

    // Set window size and camera default state
    _window.initialize("Guidestar: The New Odyssey", 1920 * 2, 1080 * 2, 2.0, 60);
    _camera.set_zoom(DBL_MAX);

    // Initialize GUI-dependent systems
    gfx::initialize(_window);
    input::initialize(_window, _camera);
    _gui.initialize(_window, _simulation, _cmd_queue);

    // Initialize simulation
    _simulation.initialize();

    // Mark game as initialized
    _bitflags.set(bitflag::INITIALIZED, true);
    return true;
}

int Game::run() {
    assert(_bitflags[bitflag::INITIALIZED]);

    // TEMP set camera zoom level
    double screen_w = _window.width_logical();
    double system_w = 50;
    double zoom = 2 * system_w / screen_w;
    _camera.set_zoom(zoom);
    // TEMP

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
        while (std::optional e = _window.base().pollEvent()) { handle_event(*e); }
        if (!_bitflags[bitflag::RUNNING]) { break; }
        if (_window.base().hasFocus()) { process_state(); }

        // Execute console commands
        while (!_cmd_queue.empty()) {
            cmd::execute(*this, _cmd_queue.front());
            _cmd_queue.pop();
        }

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
        gfx::fill_screen({ 10, 10, 10, 255 });
        render_map();
        _gui.display();
        _window.display();
    }

    // Exit game
    _window.close();
    return 0;
}

void Game::set_dpi(double dpi) {
    _window.set_dpi(dpi);
    _camera.rebuild();
    _gui.update_dpi();
}

void Game::set_tps(uint32 tps) { _tps = std::min<uint32>(1, tps); }

void Game::handle_event(const sf::Event& event) {
    // Check game close event
    if (event.is<sf::Event::Closed>()) { on_window_close(); return; }

    // TEMP
    static bool generated = false;
    if (!generated && input::is_key_press(event, input::key::G)) {
        generate_galaxy(_simulation);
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
            _camera.zoom_preserve_point(0.1 * -scroll, mouse_position);
        }

        // Camera pan
        if (input::is_button_held(input::button::LEFT)) {
            vec2 cursor_pos = _camera.screen_to_galaxy(mouse_position);
            vec2 delta = input::get_mouse_down_map() - cursor_pos;
            _camera.shift(delta);
        }
    }

    // Clear input state for next frame
    input::reset_delta_scroll();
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
    double map_width = _camera.bounding_box().width();

    // Cull all moons and planets if the camera spans more than 0.25 LY horizontally
    if (map_width > units::LY_TO_AU / 4) {
        level = cull_level::PLANETS;
    // Cull all moons if the camera spans more than 10 AU horizontally
    } else if (map_width > 10) {
        level = cull_level::MOONS;
    }

    std::vector<id_t> to_render = query_map(_simulation, _camera.bounding_box());
    zoom_cull(to_render, level);

    for (id_t id: to_render) {
        const cmp::move& cmp = _simulation.move_ctx.get_component(id);
        vec2 screen_pos = _camera.galaxy_to_screen(cmp.position);
        gfx::draw_circle(screen_pos, 1.25, color::WHITE);
    }
}

void Game::zoom_cull(std::vector<id_t>& list, cull_level level) const {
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
