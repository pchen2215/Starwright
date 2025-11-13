#include "game.h"
#include "common/tempo.h"

// TEMP
#include "common/math/aabb.h"
int FPS = 60;
// TEMP

Game::Game(): _tps(1) { }

bool Game::initialize() {
    // Set default metaflags
    _bitflags.set(bitflag::INITIALIZED, false);
    _bitflags.set(bitflag::RUNNING, true);
    _bitflags.set(bitflag::PAUSED, true);

    // Create window
    _window = gfx::create_rwindow("Guidestar: The New Odyssey", 1280, 720);
    _renderer = _window.create_renderer();

    // Create GUI and set DPI
    gui::set_theme("resources/themes/dark.txt");
    gui::setup(_window, _renderer, _gui);
    _gui.set_font("resources/fonts/OutfitMedium.ttf");
    bind_gui();
    set_dpi(2);

    // Initialize simulation
    _simulation.initialize();

    // Mark game as initialized
    _bitflags.set(bitflag::INITIALIZED, true);
    return true;
}

void Game::run() {
    assert(_bitflags[bitflag::INITIALIZED]);

    // TEMP set camera zoom level
    double screen_w = gfx::px_logical(_renderer, _window.width());
    double system_w = 50;
    double zoom = 2 * system_w / screen_w;
    _viewport.set_zoom(zoom);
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
        _renderer.clear(20, 20, 20, 255);
        render_map();
        _gui.display();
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
    _viewport.update_screen_properties(_gui);
    bool consumed = false;

    // TEMP
    static bool g = false;
    static bool dragging = false;
    static vec2 drag_down;
    static vec2 drag_down_map;
    static vec2 drag_curr;
    // TEMP

    // Pass event to GUI
    consumed = gui::handle_event(_gui, e);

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
            // H key press to hide/show dockpanel
            case SDL_SCANCODE_H:
                _gui.toggle_dockpanel();
                return;
            // L key press to move dockpanel left of viewport
            case SDL_SCANCODE_L:
                _gui.dockpanel.set_side(tgui::AutoLayout::Left);
                return;
            // R key press to move dockpanel right of viewport
            case SDL_SCANCODE_R:
                _gui.dockpanel.set_side(tgui::AutoLayout::Right);
                return;
            // Space key press to pause/unpause the simulation
            case SDL_SCANCODE_SPACE:
                _bitflags.flip(bitflag::PAUSED);
                return;
            // - key press to zoom out
            case SDL_SCANCODE_MINUS:
                _viewport.zoom_in(0.1);
                return;
            // + key press to zoom in
            case SDL_SCANCODE_EQUALS:
                _viewport.zoom_in(-0.1);
                return;
            default: return;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            if (e.button.button == SDL_BUTTON_LEFT && _gui.over_viewport({ e.button.x, e.button.y })) {
                dragging = true;
                /* TODO: change default cursor to move cursor */
                drag_down = { e.button.x, e.button.y };
                drag_down = gfx::px_logical(_renderer, drag_down);
                drag_down_map = _viewport.to_map(drag_down);
            }
            return;
        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (e.button.button == SDL_BUTTON_LEFT) {
                dragging = false;
                /* TODO: change move cursor back to default cursor */
            }
            return;
        case SDL_EVENT_MOUSE_MOTION:
            if (dragging && _gui.over_viewport({ e.motion.x, e.motion.y })) {
                drag_curr = { e.motion.x, e.motion.y };
                drag_curr = gfx::px_logical(_renderer, drag_curr);
                _viewport.shift(drag_down_map - _viewport.to_map(drag_curr));
            }
            return;
        default: return;
    }
}

void Game::bind_gui() {
    // Create menubar callbacks
    auto on_maximize = [&w = _window]{ w.is_maximized() ? w.restore() : w.maximize(); };
    auto on_close = [&bf = _bitflags]{ bf.set(bitflag::RUNNING, false); };

    // Bind menubar callbacks
    _gui.menubar.menus->connectMenuItem("Game", "Exit", on_close);
    _gui.menubar.minimize_button->onPress(&gfx::rwindow::minimize, std::ref(_window));
    _gui.menubar.maximize_button->onPress(on_maximize);
    _gui.menubar.close_button->onPress(on_close);
}

/*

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
    _tgui.handleEvent(event);
    // _gui.handle_event(event);

    // Check keybinds
    // if (!_gui.textbox_focused() && input::is_key_press(event, input::key::SPACE)) {
    //     _bitflags.flip(bitflag::PAUSED);
    //     return;
    // }
}

void Game::process_state() {
    vec2 mouse_position = input::get_mouse_position();
    // if (_gui.cursor_on_map()) {
    //     // Camera zoom
    //     double scroll = input::get_delta_scroll();
    //    if (scroll != 0.0) {
    //        scroll /= scroll > 0.0 ? scroll : -scroll;
    //        scroll *= input::is_key_held(input::key::SHIFT) ? 3.0 : 1.0;
    //        _camera.zoom_preserve_point(0.1 * -scroll, mouse_position);
    //    }
    //
    //    // Camera pan
    //    if (input::is_button_held(input::button::LEFT)) {
    //        vec2 cursor_pos = _camera.screen_to_galaxy(mouse_position);
    //        vec2 delta = input::get_mouse_down_map() - cursor_pos;
    //        _camera.shift(delta);
    //    }
    //}

    // Clear input state for next frame
    input::reset_delta_scroll();
}

*/

void Game::render_map() {

    // THIS ENTIRE FUNCTION WILL NEED TO BE UPDATED IN THE FUTURE
    // Maybe...
    // The map should display the names of stuff marked on the map.
    // So moons, planets, stars, etc need to be labeled
    // And ships too
    // So eventually there must be a way to query the name of an object from inside this function.
    // Also, objects should not be a constant size. They should change size based on the
    // zoom level...

    // Constrain renderer to GUI viewport
    _viewport.update_screen_properties(_gui);
    vec2 viewport = _renderer.constrain(_gui.viewport);
    _renderer.set_color(15, 15, 15, 255);
    gfx::render_rect(_renderer, 0, 0, viewport.x, viewport.y);

    // Determine culling level
    cull_level level = cull_level::NONE;
    double map_width = _viewport.bounds().width();

    // Cull all moons and planets if the camera spans more than 0.25 LY horizontally
    if (map_width > units::LY_TO_AU / 4) {
        level = cull_level::PLANETS;
    // Cull all moons if the camera spans more than 10 AU horizontally
    } else if (map_width > 10) {
        level = cull_level::MOONS;
    }

    std::vector<id_t> to_render = query_map(_simulation, _viewport.bounds());
    zoom_cull(to_render, level);

    for (id_t id: to_render) {
        _renderer.set_color(255, 255, 255, 255);
        const cmp::move& cmp = _simulation.move_ctx.get_component(id);
        vec2 screen_pos = _viewport.to_screen(cmp.position);
        gfx::render_circle(_renderer, screen_pos, 1.25);
    }

    // Restore renderer viewport to entire screen
    _renderer.unconstrain();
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
