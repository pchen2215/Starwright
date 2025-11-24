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
        auto generate = [&s = g._simulation] {
            static bool generated = false;
            if (!generated) {
                generate_galaxy(s);
                generated = true;
            }
        };
        mb.menus->connectMenuItem("Game", "New Game", generate);
        // TEMP
    }

    // Bind viewport callback
    lyt::Viewport& vp = l._viewport; {
        // Make aliases
        const MoveContext& ctx = g._simulation.move_ctx;
        const AABB& bounds = l._viewport._bounds;
        const double& zoom = l._viewport._zoom;

        // Create and bind callback
        vp._get_display_info = [&ctx, &bounds, &zoom]()->auto& {
            static std::vector<display_info> to_display;
            to_display.clear();
            for (id_t id: ctx.query(bounds)) {
                to_display.emplace_back(id, ctx.get_component(id).position);
            }
            return to_display;
        };
    }
}
