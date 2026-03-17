#include "layout.h"
#include "gui/utility.h"
#include "simulation/view.h"
#include "sys/event_router.h"

gui::Layout::Layout(): _dragging(false) { }

void gui::Layout::create(gfx::rwindow window, gfx::renderer renderer) {
    assert(renderer.good());

    // Link window and renderer to GUI
    _base.setWindow(window.base, renderer.base);
    _base.setTextSize(13);
    _base.setKeyboardNavigationEnabled(false);
    _base.setTabKeyUsageEnabled(false);

    // Set up main wrapper
    _wrap_group = tgui::Group::create();
    _wrapper = tgui::Panel::create(); {
        _wrapper->add(_wrap_group);
        _base.add(_wrapper);
        auto r = _wrapper->getRenderer();
        r->setBorderColor(_theme[theme::CMP_BASE_HEAVY]);
        r->setBackgroundColor(tgui::Color::Transparent);
        toggle_window_border(!window.is_maximized());
    }

    // Set up window elements
    _menubar.init(_theme);
    _toolbar.init();
    _dockpanel.init(tgui::AutoLayout::Left);
    _viewport.create(_theme);

    // Set up wrapper for lower elements
    _lower_wrapper = tgui::Group::create(); {
        _lower_wrapper->setAutoLayout(tgui::AutoLayout::Fill);
        _lower_wrapper->add(_toolbar);
        _lower_wrapper->add(_dockpanel);
        _lower_wrapper->add(_viewport.base);
        auto r = _lower_wrapper->getRenderer();
        r->setPadding(5);
    }

    // Attach widgets to GUI
    _wrap_group->add(_menubar);
    _wrap_group->add(_lower_wrapper);
}

void gui::Layout::subscribe_to_router(sys::evt::router& rt) {
    // Subscribe all child widgets
    _viewport.subscribe_to_router(rt);
    _wm.subscribe_to_router(rt);

    // Mouse button down
    rt.subscribe(SDL_EVENT_MOUSE_BUTTON_DOWN, [&](const SDL_Event& e) {
        if (e.button.button != SDL_BUTTON_LEFT) { return; }
        auto [x, y] = util::to_window_pos(_base, e.button.x, e.button.y);
        tgui::Widget::Ptr pt = _base.getWidgetAtPos(tgui::Vector2f(x, y), true);
        if (pt == _menubar._menus) {
            _dragging = true;
            _drag_down = { e.button.x, e.button.y };
        }
    });

    // Mouse button up
    rt.subscribe(SDL_EVENT_MOUSE_BUTTON_UP, [&](const SDL_Event& e) {
        if (e.button.button != SDL_BUTTON_LEFT) { return; }
        if (_dragging) { _dragging = false; }
    });

    // Mouse motion
    rt.subscribe(SDL_EVENT_MOUSE_MOTION, [&]() {
        if (!_dragging) { return; }
        f32 x = 0;
        f32 y = 0;
        SDL_GetGlobalMouseState(&x, &y);
        exl::vec2f pos = { x - _drag_down.x, y - _drag_down.y };

        // Ensure menubar stays in usable display area
        SDL_Rect area = { };
        SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &area);
        auto [w, h] = _menubar->getFullSize();
        h += _wrapper->getRenderer()->getBorders().getTop();
        f32 y_max = area.h - _base.mapCoordsToPixel({ w, h }).y;
        pos.y = std::clamp(pos.y, 0.0f, y_max);
        SDL_SetWindowPosition(_base.getWindow(), pos.x, pos.y);
    });
}

bool gui::Layout::handle_event(const SDL_Event& e) {
    _base.handleEvent(e);

    /* TODO: implement all event handling related to the GUI... */

    return false;
}

void gui::Layout::update(const game& g, const sim::view& v) {
    // Update static widgets
    _toolbar.update(g, v);
    _viewport.update(g, v);

    // Update dynamic widgets
    for (updatable* u: _updatables) {
        u->update(g, v);
    }
}

void gui::Layout::display(gfx::renderer r) {
    _viewport.display(r);
    _base.draw();
}

const gui::theme::data& gui::Layout::get_theme() const { return _theme; }
void gui::Layout::set_theme(const theme::data& th) { _theme = th; }

void gui::Layout::set_dpi(f32 dpi) {
    _base.setRelativeView({ 0, 0, 1 / dpi, 1 / dpi });
    tgui::getBackend()->setFontScale(dpi);
}

void gui::Layout::set_font(const std::string& file) {
    _base.setFont(tgui::Font(file));
}

void gui::Layout::toggle_window_border(bool on) {
    auto r = _wrapper->getRenderer();
    r->setBorders(on ? 2 : 0);
}
