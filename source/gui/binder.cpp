#include "binder.h"
#include "game/game.h"
#include "layout/layout.h"

void gui::binder::bind(Game& g, Layout& l) {
    // Create menubar callbacks
    auto maximixe = [&w = g._window, &l = l] {
        if (w.is_maximized()) {
            w.restore();
            l._base.removeAllWidgets();
            l._base.add(l._window_wrapper);
            l._window_wrapper->add(l._menubar.wrapper);
            l._window_wrapper->add(l._lower_wrapper);
        } else {
            w.maximize();
            l._window_wrapper->removeAllWidgets();
            l._base.removeAllWidgets();
            l._base.add(l._menubar.wrapper);
            l._base.add(l._lower_wrapper);
        }
    };
    auto exit = [&b = g._bitflags] { b.set(Game::bitflag::RUNNING, false); };

    // Bind menubar callbacks
    l._menubar.menus->connectMenuItem("Game", "Exit", exit);
    l._menubar.minimize_button->onPress(&gfx::rwindow::minimize, std::ref(g._window));
    l._menubar.maximize_button->onPress(maximixe);
    l._menubar.close_button->onPress(exit);
}
