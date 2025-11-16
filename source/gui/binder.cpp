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
    auto exit = [&b = g._bitflags] { b.set(Game::bitflag::RUNNING, false); };

    // Bind menubar callbacks
    l._menubar.menus->connectMenuItem("Game", "Exit", exit);
    l._menubar.minimize_button->onPress(&gfx::rwindow::minimize, std::ref(g._window));
    l._menubar.maximize_button->onPress(maximixe);
    l._menubar.close_button->onPress(exit);
}
