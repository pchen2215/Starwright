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
    const f32 b = gui::gui::WINDOW_BORDER_WIDTH;
    const f32 mb_h = gui::widget::menubar::HEIGHT;
    const f32 mmc_w = gui::widget::menubar::BUTTONS_WIDTH;

    // Check if the position is in the area
    const bool in_x = x < w - b - mmc_w;
    const bool in_y = y < b + mb_h;
    return in_x && in_y;
}

// =======================================================================================

void gui::gui::init(game& g, gfx::rwindow window, gfx::renderer renderer) {
    assert(renderer.good());
    _window = window;

    // Link window and renderer to GUI
    _core.setWindow(_window.base, renderer.base);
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

    // Initialize layout
    auto layout = tgui::Group::create();
    layout->setAutoLayout(tgui::AutoLayout::Fill);
    layout->getRenderer()->setPadding(4);
    _base->add(layout);

    // Initialize main GUI elements
    _menubar.init(_theme);
    _toolbar.init();
    _dockpanel.init(tgui::AutoLayout::Left);
    _viewport.create(_theme);

    // Add GUI elements to layout
    _base->add(_menubar);
    layout->add(_toolbar);
    layout->add(_viewport.base);

    // Bind callbacks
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
        const auto [x, y] = util::to_window_pos(_core, e.button.x, e.button.y);
        const f32 w = _core.getContainer()->getFullSize().x;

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
        f32 x = 0, y = 0;
        SDL_GetGlobalMouseState(&x, &y);
        SDL_SetWindowPosition(_window.base, x - __drag_st.down.x, y - __drag_st.down.y);
    });
}

// =======================================================================================

void gui::gui::handle_event(game& g, const SDL_Event& e) {
    _core.handleEvent(e);
}

// =======================================================================================

void gui::gui::bind_callbacks(game& g) {
    // Minimize button callback
    _menubar.on_minimize([this]() {
        _window.minimize();
    });

    // Maximize button callback
    _menubar.on_maximize([this]() {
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
    _menubar.set_callback("Game", "Settings", [this, &g]() {
        // Create window
        widget::subwindow* w = _wm.create(_theme);
        w->set_title("Settings");
        w->set_size(settings_menu::WIDTH, settings_menu::HEIGHT);
        _core.add(*w);

        // Create menu
        settings_menu* sm = new settings_menu;
        _to_update.insert(sm);
        sm->init(g);
        w->set_content(*sm);

        // Bind callbacks
        w->on_close([this, sm]() {
            _to_update.erase(sm);
            delete sm;
        });
        sm->on_cancel([w]() {
            w->trigger_close();
        });
    });
    _menubar.set_callback("Game", "Exit", [&g]() {
        g.set_flag(game::FLAG_RUNNING, false);
    });

}

// =======================================================================================
