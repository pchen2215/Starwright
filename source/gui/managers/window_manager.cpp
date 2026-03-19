#include "window_manager.h"
#include "gui/utility.h"
#include "gui/widgets/subwindow.h"
#include "sys/event_router.h"

using namespace gui::widget;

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
        if (e.button.button != SDL_BUTTON_LEFT || _windows.empty()) { return; }
        tgui::BackendGui& gui = *_windows.begin()->first->_base->getParentGui();
        auto [x, y] = util::to_window_pos(gui, e.motion.x, e.motion.y);

        // Check if mouse down on window
        subwindow* w = nullptr;
        for (auto& elem: _windows) {
            subwindow& curr = *elem.first;
            if (gui.getWidgetAtPos({ x, y }, false) == curr._base) {
                auto [wx, wy] = curr.absolute_position();

                // Filter by y
                if (y < wy || wy + subwindow::TITLE_BAR_HEIGHT + 1 < y) {
                    continue;
                }

                // Filter by x
                const f32 dx = curr.size().x - curr._buttons->getSize().x - 1;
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
    rt.subscribe(SDL_EVENT_MOUSE_BUTTON_UP, [d = &_dragging]() {
        *d = nullptr;
    });

    // Detect drag motion
    rt.subscribe(SDL_EVENT_MOUSE_MOTION, [&](const SDL_Event& e) {
        if (!_dragging) { return; }
        tgui::BackendGui& gui = *_windows.begin()->first->_base->getParentGui();
        auto [x, y] = util::to_window_pos(gui, e.motion.x, e.motion.y);

        /* TODO: exit here if the mouse is not inside the window */

        _dragging->set_position(tgui::Vector2f(x, y) - _drag_offset);
    });
}

// =======================================================================================

void gui::window_manager::register_window(subwindow* w) {
    _windows[w] = { };

    // Window close callback
    w->_buttons.on_close([self = this, w]() {
        if (self->_dragging == w) {
            self->_dragging = nullptr;
        }
        w->_base->getParentGui()->remove(w->_base);
        self->_windows.erase(w);
        delete w;
    });
}

// =======================================================================================
