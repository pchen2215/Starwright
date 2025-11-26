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
        vp.get_display_info = [&inspector, &bounds, &zoom]()->auto& {
            static std::vector<display_info> to_display;
            to_display.clear();

            // Slightly expand bounds for smooth edge cutoff
            double x_padding = bounds.width() / 20;
            double y_padding = bounds.height() / 20;
            vec2 padded_tl = bounds.get_corner(AABB::TL) + vec2(-x_padding, y_padding);
            vec2 padded_br = bounds.get_corner(AABB::BR) + vec2(x_padding, -y_padding);

            // Query for objects to display
            for (id_t id: inspector.query_map(AABB(padded_tl, padded_br))) {
                to_display.emplace_back(id, inspector.query_position(id));
            }

            // TEMP WIP
            // Filter moons from display info if zoomed out enough
            constexpr double ZOOM_LEVEL_EX_MOON = 0.0;
            if (zoom > ZOOM_LEVEL_EX_MOON) {
                size_t i = 0;
                while (i < to_display.size()) {

                }
            }

            // Filter planets from display info if zoomed out enough
            constexpr double ZOOM_LEVEL_EX_PLANET = 0.0;
            if (zoom > ZOOM_LEVEL_EX_PLANET) {
                size_t i = 0;
                while (i < to_display.size()) {

                }
            }
            // TEMP WIP

            // Return
            return to_display;
        };
    }
}
