#include "window_manager.h"
#include "gui/utility.h"
#include "gui/widgets/subwindow.h"
#include "sys/event_router.h"

using namespace gui::widget;

// =======================================================================================

/// <summary>
/// Checks if a mouse down event is the start of a window drag behavior.
/// </summary>
/// <param name="pos">The position of the mouse click.</param>
/// <param name="w">The subwindow.</param>
/// <returns>true if the dragging logic should begin, else false.</returns>
static bool drag_start(const exl::vec2f pos, const subwindow* w) {
    tgui::Panel::Ptr window = *w;
    auto [x, y] = (*w)->getAbsolutePosition();
    if (pos.y < y || y + subwindow::TITLE_BAR_HEIGHT < pos.y) {
        return false;
    }
    return (x <= pos.x && pos.x <= x + w->size().x - 101);
}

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
        tgui::BackendGui& gui = *(*_windows.begin()->first)->getParentGui();
        auto [x, y] = util::to_window_pos(gui, e.motion.x, e.motion.y);

        // Check if mouse down on window
        subwindow* w = nullptr;
        for (auto& elem: _windows) {
            if (drag_start({ x, y }, elem.first)) {
                w = elem.first;
                break;
            }
        }

        // Start dragging logic
        if (w != nullptr) {
            _dragging = w;
            _drag_offset = tgui::Vector2f(x, y) - (*w)->getAbsolutePosition();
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

        _dragging->_base->setPosition(tgui::Vector2f(x, y) - _drag_offset);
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
