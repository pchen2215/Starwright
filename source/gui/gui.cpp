#include "gui.h"
#include "game.h"
#include "utility.h"
#include <exl/rect.h>

#include "menus/settings_menu.h"

// =======================================================================================

struct drag_state {
    bool drag = true;
    exl::vec2f down;
};

static drag_state __drag_st;

// =======================================================================================

/// <summary>
/// Checks if starting drag behavior at the specified position should trigger window
/// move logic.
/// </summary>
/// <param name="x">The x-value of the position.</param>
/// <param name="y">The y-value of the position.</param>
/// <param name="w">The width of the window.</param>
/// <returns>true if move behavior should begin, else false.</returns>
static bool drag_move_begin(const f32 x, const f32 y, const f32 w) {
    const f32 border = gui::gui::WINDOW_BORDER_WIDTH;
    const f32 mb_h = gui::widget::menubar::HEIGHT;
    const f32 mmc_w = gui::widget::menubar::BUTTONS_WIDTH;

    // Check if the position is in the area
    const bool in_x = border < x && x < w - border - mmc_w;
    const bool in_y = border < y && y < border + mb_h;
    return in_x && in_y;
}

// =======================================================================================

void gui::gui::init(game& g, gfx::rwindow window, gfx::renderer renderer) {
    assert(renderer.good());
    _window = window;

    // Link window and renderer to GUI
    _core.setWindow(window.base, renderer.base);
    _core.setTextSize(13);
    _core.setKeyboardNavigationEnabled(false);
    _core.setTabKeyUsageEnabled(false);

    // Initialize base panel
    _base = tgui::Panel::create();
    _base->getRenderer()->setBackgroundColor(tgui::Color::Transparent);
    if (!_window.is_maximized()) {
        _base->getRenderer()->setBorders(WINDOW_BORDER_WIDTH);
    }
    _core.add(_base);

    // Initialize wrapper
    auto wrapper = tgui::Group::create();
    wrapper->setAutoLayout(tgui::AutoLayout::Fill);
    wrapper->getRenderer()->setPadding(4);
    _base->add(wrapper);

    // Initialize main GUI elements
    _menubar.init(_theme);
    _toolbar.init();
    _dockpanel.init(tgui::AutoLayout::Left);
    _viewport.create(_theme);

    // Add GUI elements to layout
    _base->add(_menubar);
    wrapper->add(_toolbar);
    wrapper->add(_viewport.base);

    // Bind callback
    bind_callbacks(g);
}

// =======================================================================================

void gui::gui::subscribe_to_router(sys::evt::router& rt) {
    _viewport.subscribe_to_router(rt);
    _wm.subscribe_to_router(rt);

    // Drag begin
    rt.subscribe(SDL_EVENT_MOUSE_BUTTON_DOWN, [this](const SDL_Event& e) {
        if (e.button.button != SDL_BUTTON_LEFT) { return; }
        if (_window.is_maximized()) { return; }
        auto [x, y] = util::to_window_pos(_core, e.button.x, e.button.y);
        auto [w, h] = _core.getContainer()->getSize();

        // Ignore if cursor is over subwindow
        auto pt = _core.getWidgetAtPos({ x, y }, false);
        if (pt != _base) { return; }

        // Check for drag begin
        if (__drag_st.drag = drag_move_begin(x, y, w)) {
            __drag_st.down = { e.button.x, e.button.y };
        }
    });

    // Drag end
    rt.subscribe(SDL_EVENT_MOUSE_BUTTON_UP, [this](const SDL_Event& e) {
        if (e.button.button != SDL_BUTTON_LEFT) { return; }
        __drag_st.drag = false;
    });

    // Drag logic
    rt.subscribe(SDL_EVENT_MOUSE_MOTION, [this](const SDL_Event& e) {
        if (_window.is_maximized() || !__drag_st.drag) { return; }

        // Move window position
        f32 x = 0;
        f32 y = 0;
        SDL_GetGlobalMouseState(&x, &y);
        SDL_SetWindowPosition(_window.base, x - __drag_st.down.x, y - __drag_st.down.y);
    });
}

// =======================================================================================

void gui::gui::handle_event(const SDL_Event& e, game& g) {
    _core.handleEvent(e);

    if (e.type != SDL_EVENT_KEY_DOWN) { return; }
    if (e.key.scancode == SDL_SCANCODE_P) {
        widget::subwindow* w = _wm.create_window(_theme);
        w->set_size(settings_menu::WIDTH, settings_menu::HEIGHT);
        w->set_title("Settings");
        _core.add(*w);

        settings_menu* sm = new settings_menu;
        _to_update.insert(sm);
        sm->init(g);
        sm->on_cancel([w]() {
            w->trigger_close();
        });
        w->set_content(*sm);

        w->on_close([this, sm]() {
            _to_update.erase(sm);
            delete sm;
        });
    }
}

// =======================================================================================

void gui::gui::bind_callbacks(game& g) {
    // Minimize button callback
    _menubar.on_minimize([this, &g]() {
        _window.minimize();
    });

    // Maximize button callback
    _menubar.on_maximize([this, &g]() {
        auto r = _base->getRenderer();
        if (_window.is_maximized()) {
            r->setBorders(WINDOW_BORDER_WIDTH);
            _window.restore();
        } else {
            r->setBorders(0);
            _window.maximize();
        }
    });

    // Close button callback
    _menubar.on_close([&g]() {
        g.set_flag(game::FLAG_RUNNING, false);
    });

    // Menubar callbacks
    _menubar.set_callback("Game", "New Game", [&g]() {
        g.generate_galaxy();
    });
    _menubar.set_callback("Game", "Exit", [&g]() {
        g.set_flag(game::FLAG_RUNNING, false);
    });

}

// =======================================================================================
