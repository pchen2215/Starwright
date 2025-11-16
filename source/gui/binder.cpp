#include "binder.h"
#include "game/game.h"
#include "layout/layout.h"

void gui::binder::bind(Game& g, Layout& l) {
    // Create menubar callbacks
    auto on_maximize = [&w = g._window] { w.is_maximized() ? w.restore() : w.maximize(); };
    auto on_close = [&b = g._bitflags] { b.set(Game::bitflag::RUNNING, false); };

    // Bind menubar callbacks
    l._menubar.menus->connectMenuItem("Game", "Exit", on_close);
    l._menubar.minimize_button->onPress(&gfx::rwindow::minimize, std::ref(g._window));
    l._menubar.maximize_button->onPress(on_maximize);
    l._menubar.close_button->onPress(on_close);
}
