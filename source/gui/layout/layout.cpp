#include "layout.h"
#include "event/dispatcher.h"
#include "event/state.h"
#include "gui/utility.h"
#include "inspector/inspector.h"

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
        _subwindows.initialize(_wrapper);
        auto r = _wrapper->getRenderer();
        r->setBorderColor(_theme.base_heavy);
        r->setBackgroundColor(tgui::Color::Transparent);
        toggle_window_border(!window.is_maximized());
    }

    // Set up window elements
    _menubar = lyt::menubar::create(_theme);
    _top_bar = tgui::Panel::create(); {
        _top_bar->setAutoLayout(tgui::AutoLayout::Top);
        _top_bar->setHeight("15%");
    }
    _dockpanel = lyt::dockpanel::create(tgui::AutoLayout::Left);
    _viewport.create(_theme);

    // Set up wrapper for window elements
    _lower_wrapper = tgui::Group::create(); {
        _lower_wrapper->setAutoLayout(tgui::AutoLayout::Fill);
        _lower_wrapper->add(_top_bar);
        _lower_wrapper->add(_dockpanel.wrapper);
        _lower_wrapper->add(_viewport.base);
        auto r = _lower_wrapper->getRenderer();
        r->setPadding(5);
    }

    // Attach widgets to GUI
    _wrap_group->add(_menubar.wrapper);
    _wrap_group->add(_lower_wrapper);
}

void gui::Layout::subscribe_events(ev::Dispatcher& dispatcher) {
    // Subscribe all child widgets
    _viewport.subscribe_events(dispatcher);

    // Mouse button down
    std::function efunc = [&](const SDL_Event& e) {
        if (e.button.button != SDL_BUTTON_LEFT) { return; }
        auto [x, y] = to_window_pos(_base, e.button.x, e.button.y);
        tgui::Widget::Ptr pt = _base.getWidgetAtPos(tgui::Vector2f(x, y), true);
        if (pt == _menubar.menus) {
            _dragging = true;
            _drag_down = { e.button.x, e.button.y };
        }
    };
    dispatcher.subscribe(SDL_EVENT_MOUSE_BUTTON_DOWN, efunc);

    // Mouse button up
    efunc = [&](const SDL_Event& e) {
        if (e.button.button != SDL_BUTTON_LEFT) { return; }
        if (_dragging) { _dragging = false; }
    };
    dispatcher.subscribe(SDL_EVENT_MOUSE_BUTTON_UP, efunc);

    // Mouse motion
    efunc = [&](const SDL_Event& e) {
        if (!_dragging) { return; }
        float x = 0;
        float y = 0;
        SDL_GetGlobalMouseState(&x, &y);
        vec2 pos = { x - _drag_down.x, y - _drag_down.y };

        // Ensure menubar stays in usable display area
        SDL_Rect area = { };
        SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &area);
        auto [w, h] = _menubar.wrapper->getFullSize();
        h += _wrapper->getRenderer()->getBorders().getTop();
        double y_max = area.h - _base.mapCoordsToPixel({ w, h }).y;
        pos.y = std::clamp(pos.y, 0.0, y_max);
        SDL_SetWindowPosition(_base.getWindow(), pos.x, pos.y);
    };
    dispatcher.subscribe(SDL_EVENT_MOUSE_MOTION, efunc);
}

bool gui::Layout::handle_event(const SDL_Event& e) {
    _base.handleEvent(e);

    // Forward event to viewport
    if (_viewport.handle_event(e)) { return true; }


    /* TODO: implement all event handling related to the GUI... */


    return false;
}

void gui::Layout::update(const Inspector& ins) {
    _viewport.update(ins);
}

void gui::Layout::display(gfx::renderer r) {
    _viewport.display(r);
    _base.draw();
}

const gui::theme& gui::Layout::get_theme() const { return _theme; }
void gui::Layout::set_theme(const theme& th) { _theme = th; }

void gui::Layout::set_dpi(float dpi) {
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
