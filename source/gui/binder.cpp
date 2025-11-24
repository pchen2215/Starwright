#include "binder.h"
#include "game/game.h"
#include "layout/layout.h"

void gui::binder::bind(Game& g, Layout& l) {
    // Create menubar callbacks
    auto maximixe = [&w = g._window, &l = l] {
        bool maximized = w.is_maximized();
        l.toggle_window_border(maximized);
        maximized ? w.restore() : w.maximize();
    };

    // Bind menubar callbacks
    l._menubar.menus->connectMenuItem("Game", "Exit", &Game::stop, std::ref(g));
    l._menubar.minimize_button->onPress(&gfx::rwindow::minimize, std::ref(g._window));
    l._menubar.maximize_button->onPress(maximixe);
    l._menubar.exit_button->onPress(&Game::stop, std::ref(g));

    // TEMP
    auto generate = [&s = g._simulation] {
        static bool generated = false;
        if (!generated) {
            generate_galaxy(s);
            generated = true;
        }
    };
    l._menubar.menus->connectMenuItem("Game", "New Game", generate);
    // TEMP

    // Create and bind viewport callback
    const MoveContext& move_ctx = g._simulation.move_ctx;
    auto fetch_for_display = [&ctx = move_ctx](AABB bounds)->std::vector<display_info>& {
        static std::vector<display_info> to_display;
        to_display.clear();
        for (id_t id: ctx.query(bounds)) {
            to_display.emplace_back(id, ctx.get_component(id).position);
        }
        return to_display;
    };
    l._viewport.bind(std::function(fetch_for_display));
}
