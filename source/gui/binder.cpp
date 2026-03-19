#include "binder.h"
#include "game.h"
#include "layout/layout.h"
#include "sys/in.h"

void gui::binder::bind(game& g, Layout& l) {
    // Bind menubar callbacks
    lyt::menubar& mb = l._menubar; {
        // Bind callbacks
        mb._menus->connectMenuItem("Game", "Exit", &game::set_flag, &g, game::FLAG_RUNNING, false);
        mb._buttons.on_minimize([&g]() {
            g._window.minimize();
        });
        mb._buttons.on_maximize([&g, &l]() {
            const bool maximized = g._window.is_maximized();
            l.toggle_window_border(maximized);
            maximized ? g._window.restore() : g._window.maximize();
        });
        mb._buttons.on_close([&g]() {
            g.set_flag(game::FLAG_RUNNING, false);
        });

        // TEMP
        mb._menus->connectMenuItem("Game", "New Game", &sim::instance::generate_galaxy, &g._simulation);
        // TEMP
    }

    // Bind toolbar callbacks
    lyt::toolbar& tb = l._toolbar; {
        // Bind clock callbacks
        widget::clock& clock = tb._clock;
        clock._ctl_tps->onReturnOrUnfocus([&](const tgui::String& st) {
            if (st == "") {
                clock._ctl_tps->setText(std::to_string(g.get_tps()));
            } else g.set_tps(st.toUInt());
        });
        clock._ctl_pause->onToggle([&](bool toggled) {
            g.set_flag(game::FLAG_PAUSED, toggled);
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
        clock._ctl_decrement->onPress([&]() {
            if (g.get_tps() == game::TPS_MAX) {
                assert(clock._ctl_max->isDown());
                clock._ctl_max->setDown(false);
            }

            const u32 tps = g.get_tps();
            if (sys::in::key_down(SDL_SCANCODE_LCTRL)) {
                g.set_tps(tps - 100);
            } else if (sys::in::key_down(SDL_SCANCODE_LSHIFT)) {
                g.set_tps(tps - 10);
            } else g.set_tps(tps - 1);
        });
        clock._ctl_increment->onPress([&]() {
            if (g.get_tps() == game::TPS_MAX) {
                assert(clock._ctl_max->isDown());
                clock._ctl_max->setDown(false);
            }
            
            const u32 tps = g.get_tps();
            if (sys::in::key_down(SDL_SCANCODE_LCTRL)) {
                g.set_tps(tps + 100);
            } else if (sys::in::key_down(SDL_SCANCODE_LSHIFT)) {
                g.set_tps(tps + 10);
            } else g.set_tps(tps + 1);
        });

    }
}
