#include "binder.h"
#include "game.h"
#include "layout/layout.h"

void gui::binder::bind(Game& g, Layout& l) {
    // Bind menubar callbacks
    lyt::menubar& mb = l._menubar; {
        // Create window maximization callback
        auto maximixe = [&w = g._window, &l] {
            bool maximized = w.is_maximized();
            l.toggle_window_border(maximized);
            maximized ? w.restore() : w.maximize();
        };

        // Bind menubar callbacks
        mb.menus->connectMenuItem("Game", "Exit", &Game::stop, &g);
        mb.minimize_button->onPress(&gfx::rwindow::minimize, &g._window);
        mb.maximize_button->onPress(maximixe);
        mb.exit_button->onPress(&Game::stop, &g);

        // TEMP
        mb.menus->connectMenuItem("Game", "New Game", &Simulation::generate_galaxy, &g._simulation);
        // TEMP
    }

    // Bind viewport callbacks
    lyt::Viewport& vp = l._viewport; {
        // Make aliases
        const Inspector& inspector = g._inspector;
        const AABB& bounds = vp._bounds;
        const double& zoom = vp._zoom;

        // Bind callback for querying position
        vp.get_position = [&inspector](id_t id) { return inspector.query_position(id); };

        // Create and bind callback for collecting display info
        vp.get_display_info = [&inspector](AABB bounds, double zoom)->auto& {
            static std::vector<display_info> to_display;
            to_display.clear();

            // Slightly expand bounds for smooth edge cutoff
            double x_padding = bounds.width() / 20;
            double y_padding = bounds.height() / 20;
            vec2 padded_tl = bounds.get_corner(AABB::TL) + vec2(-x_padding, y_padding);
            vec2 padded_br = bounds.get_corner(AABB::BR) + vec2(x_padding, -y_padding);

            // Query for objects to display
            for (id_t id: inspector.query_map(AABB(padded_tl, padded_br))) {
                std::string label = inspector.query_object_name(id);
                vec2 pos = inspector.query_position(id);
                to_display.emplace_back(id, std::move(label), pos);
            }

            // TEMP currently the culling mechanism treats objects of a like type exactly the same
            // ideally, culling should be determined per-object based on its estimated distance to neighboring objects
            
            // for orbital bodies they should be culled if the semi-major axis of orbit is lesser than the
            // zoom level times some constant multiple

            // Filter moons from display info if zoomed out enough
            constexpr double CULL_LEVEL_EX_MOONS = 3000000 * units::KM_TO_AU;
            constexpr double CULL_LEVEL_EX_MOON_LABELS = CULL_LEVEL_EX_MOONS / 2;
            if (zoom > CULL_LEVEL_EX_MOONS) {
                size_t i = 0;
                while (i < to_display.size()) {
                    id_t id = to_display[i].id;
                    if (inspector.query_object_type(id) == obj_type::MOON) {
                        to_display[i] = to_display.back();
                        to_display.pop_back();
                    } else i++;
                }
            } else if (zoom > CULL_LEVEL_EX_MOON_LABELS) {
                for (display_info& info: to_display) {
                    if (inspector.query_object_type(info.id) == obj_type::MOON) {
                        info.label = "";
                    }
                }
            }

            // Filter planets from display info if zoomed out enough
            constexpr double CULL_LEVEL_EX_PLANETS = 15;
            constexpr double CULL_LEVEL_EX_PLANET_LABELS = CULL_LEVEL_EX_PLANETS / 2;
            if (zoom > CULL_LEVEL_EX_PLANETS) {
                size_t i = 0;
                while (i < to_display.size()) {
                    id_t id = to_display[i].id;
                    if (inspector.query_object_type(id) == obj_type::PLANET) {
                        to_display[i] = to_display.back();
                        to_display.pop_back();
                    } else i++;
                }
            } else if (zoom > CULL_LEVEL_EX_PLANET_LABELS) {
                for (display_info& info: to_display) {
                    if (inspector.query_object_type(info.id) == obj_type::PLANET) {
                        info.label = "";
                    }
                }
            }

            // TEMP

            // Return
            return to_display;
        };
    }
}
