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
}
