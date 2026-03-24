#include "window_manager.h"
#include "gui/theme.h"
#include "gui/utility.h"
#include "gui/widgets/subwindow.h"
#include "sys/event_router.h"

// =======================================================================================

gui::window_manager::~window_manager() {
    for (auto& win: _windows) {
        delete win.first;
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
        gui::widget::subwindow* win = nullptr;
        for (auto& elem: _windows) {
            gui::widget::subwindow& curr = *elem.first;
            if (gui.getWidgetAtPos({ x, y }, false) == curr._base) {
                const auto [win_x, win_y] = curr.absolute_position();

                // Filter by y
                const f32 title_h = gui::widget::subwindow::TITLE_BAR_HEIGHT;
                if (y < win_y || win_y + title_h + 1 < y) {
                    continue;
                }

                // Filter by x
                const f32 mmc_w = gui::widget::subwindow::TITLE_BAR_BUTTONS_WIDTH;
                if (win_x <= x && x <= win_x + (curr.size().x - mmc_w - 1)) {
                    win = &curr;
                    break;
                }
            }
        }

        // Start dragging logic
        if (win != nullptr) {
            _dragging = win;
            _drag_offset = tgui::Vector2f(x, y) - win->absolute_position();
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
    widget::subwindow* win = new widget::subwindow;
    _windows[win] = { };
    win->init(th);

    // Window close callback
    win->_mmc.on_close([this, win]() {
        _dragging = _dragging == win ? nullptr : win;
        win->_base->getParentGui()->remove(win->_base);
        _windows.erase(win);
        delete win;
    });

    // Window movement callback
    win->_base->onPositionChange([this, win](const tgui::Vector2f pos) {
        tgui::BackendGui& gui = *win->_base->getParentGui();
        const auto [x, y] = win->absolute_position();
        const auto [w, h] = gui.getContainer()->getFullSize();
        _windows[win].pos = { x / w, y / h };
    });

    // Return
    return win;
}

// =======================================================================================
