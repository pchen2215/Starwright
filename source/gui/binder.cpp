#include "binder.h"
#include "game.h"
#include "layout/layout.h"

void gui::binder::bind(game& g, Layout& l) {
    // Bind menubar callbacks
    lyt::menubar& mb = l._menubar; {
        // Bind callbacks
        mb._menus->connectMenuItem("Game", "Exit", &game::stop, &g);
        mb._minimize_button->onPress(&gfx::rwindow::minimize, &g._window);
        mb._maximize_button->onPress([&]() {
            bool maximized = g._window.is_maximized();
            l.toggle_window_border(maximized);
            maximized ? g._window.restore() : g._window.maximize();
        });
        mb._exit_button->onPress(&game::stop, &g);

        // TEMP
        mb._menus->connectMenuItem("Game", "New Game", &sim::instance::generate_galaxy, &g._simulation);
        // TEMP
    }

    // Bind toolbar callbacks
    lyt::toolbar& tb = l._toolbar; {
        // Bind clock callbacks
        clock& clock = tb._clock;
        clock._ctl_tps->onReturnOrUnfocus([&](const tgui::String& st) {
            if (st == "") {
                clock._ctl_tps->setText(std::to_string(g.get_tps()));
            } else g.set_tps(st.toUInt());
        });
        clock._ctl_pause->onToggle([&](bool toggled) {
            g._bitflags.set(game::FLAG_PAUSED, toggled);
        });
        clock._ctl_max->onToggle([&](bool toggled) {
            static u32 prev = 0;
            clock._ctl_tps->setEnabled(!toggled);
            if (toggled) {
                prev = g._tps;
                g.set_tps(game::TPS_MAX);
                clock._ctl_tps->setInputValidator(tgui::EditBox::Validator::All);
            } else {
                g.set_tps(prev);
                clock._ctl_tps->setInputValidator(tgui::EditBox::Validator::UInt);
            }
        });

    }
}
