#include "window_manager.h"
#include "gui/theme.h"
#include "gui/utility.h"
#include "gui/widgets/subwindow.h"
#include "sys/event_router.h"

// =======================================================================================

gui::window_manager::~window_manager() {
    for (auto& elem: _windows) {
        delete elem.first;
    }
}

// =======================================================================================

void gui::window_manager::subscribe_to_router(sys::evt::router& rt) {
    // Detect drag begin
    rt.subscribe(SDL_EVENT_MOUSE_BUTTON_DOWN, [&](const SDL_Event& e) {
        _dragging = nullptr;
        if (e.button.button != SDL_BUTTON_LEFT || _windows.empty()) { return; }
        const tgui::BackendGui& gui = *_windows.begin()->first->_base->getParentGui();
        const auto [x, y] = util::to_window_pos(gui, e.motion.x, e.motion.y);

        // Check if mouse down on window
        gui::widget::subwindow* w = nullptr;
        for (auto& elem: _windows) {
            gui::widget::subwindow& curr = *elem.first;
            if (gui.getWidgetAtPos({ x, y }, false) == curr._base) {
                const auto [wx, wy] = curr.absolute_position();

                // Filter by y
                const f32 h = gui::widget::subwindow::TITLE_BAR_HEIGHT;
                if (y < wy || wy + h + 1 < y) {
                    continue;
                }

                // Filter by x
                const f32 bw = gui::widget::subwindow::TITLE_BAR_BUTTONS_WIDTH;
                const f32 dx = curr.size().x - bw - 1;
                if (wx <= x && x <= wx + dx) {
                    w = &curr;
                    break;
                }
            }
        }

        // Start dragging logic
        if (w != nullptr) {
            _dragging = w;
            _drag_offset = tgui::Vector2f(x, y) - w->absolute_position();
        }
    });

    // Detect drag end
    rt.subscribe(SDL_EVENT_MOUSE_BUTTON_UP, [this]() {
        _dragging = nullptr;
    });

    // Detect drag motion
    rt.subscribe(SDL_EVENT_MOUSE_MOTION, [this](const SDL_Event& e) {
        if (!_dragging) { return; }
        const tgui::BackendGui& gui = *_windows.begin()->first->_base->getParentGui();
        const auto [x, y] = util::to_window_pos(gui, e.motion.x, e.motion.y);
        const auto [w, h] = gui.getContainer()->getFullSize();

        // Ignore out-of-window events
        const bool in_x = 0 <= x && x < w;
        const bool in_y = 0 <= y && y < h;
        if (in_x && in_y) {
            _dragging->set_position(tgui::Vector2f(x, y) - _drag_offset);
        }
    });
}

// =======================================================================================

gui::widget::subwindow* gui::window_manager::create(const theme::data& th) {
    widget::subwindow* w = new widget::subwindow;
    _windows[w] = { };
    w->init(th);
    w->set_position("50% - (w / 2)", "50% - (h / 2)");

    // Window close callback
    w->_mmc.on_close([this, w]() {
        _dragging = _dragging == w ? nullptr : w;
        w->_base->getParentGui()->remove(w->_base);
        _windows.erase(w);
        delete w;
    });

    // Return
    return w;
}

// =======================================================================================
