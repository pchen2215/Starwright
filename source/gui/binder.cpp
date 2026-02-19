#include "binder.h"
#include "game.h"
#include "layout/layout.h"

void gui::binder::bind(Game& g, Layout& l) {
    // Bind menubar callbacks
    lyt::menubar& mb = l._menubar; {
        // Bind callbacks
        mb.menus->connectMenuItem("Game", "Exit", &Game::stop, &g);
        mb.minimize_button->onPress(&gfx::rwindow::minimize, &g._window);
        mb.maximize_button->onPress([&]() {
            bool maximized = g._window.is_maximized();
            l.toggle_window_border(maximized);
            maximized ? g._window.restore() : g._window.maximize();
        });
        mb.exit_button->onPress(&Game::stop, &g);

        // TEMP
        mb.menus->connectMenuItem("Game", "New Game", &sim::instance::generate_galaxy, &g._simulation);
        // TEMP
    }

    // Bind toolbar callbacks
    lyt::Toolbar& tb = l._toolbar; {
        // Bind clock callbacks
        Clock& clock = tb._clock;
        clock._ctl_tps->onReturnOrUnfocus([&](const tgui::String& st) {
            if (st == "") {
                clock._ctl_tps->setText(std::to_string(g.get_tps()));
            } else g.set_tps(st.toUInt());
        });
        clock._ctl_pause->onToggle([&](bool toggled) {
            g._bitflags.set(Game::bitflag::PAUSED, toggled);
        });
        clock._ctl_max->onToggle([&](bool toggled) {
            static u32 prev = 0;
            clock._ctl_tps->setEnabled(!toggled);
            if (toggled) {
                prev = g._tps;
                g.set_tps(-1);
                clock._ctl_tps->setInputValidator(tgui::EditBox::Validator::All);
            } else {
                g.set_tps(prev);
                clock._ctl_tps->setInputValidator(tgui::EditBox::Validator::UInt);
            }
        });

    }
}
