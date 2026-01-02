#include "layout.h"
#include "event/state.h"
#include "inspector/inspector.h"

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
        r->setBorderColor(_theme.base_heavy);
        r->setBackgroundColor(tgui::Color::Transparent);
        toggle_window_border(!window.is_maximized());
    }

    // Set up window elements
    _menubar = lyt::create_menubar(_theme);
    _top_bar = tgui::Panel::create(); {
        _top_bar->setAutoLayout(tgui::AutoLayout::Top);
        _top_bar->setHeight("15%");
    }
    _dockpanel = lyt::create_dockpanel(tgui::AutoLayout::Left);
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

bool gui::Layout::handle_event(const SDL_Event& e) {
    bool consumed = _base.handleEvent(e);

    // Check for exit event
    if (e.type == SDL_EVENT_QUIT) { return false; }
    
    // Handle window dragging
    static bool dragging = false;
    static vec2 drag_down; {
        if (_dragging) { _dragging = ev::state::button_down(SDL_BUTTON_LEFT); }

        // Detect window drag begin
        auto [x, y] = _base.mapPixelToCoords(_base.getLastMousePosition());
        if (_base.getWidgetAtPos({ x, y }, true) == _menubar.menus) {
            if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                if (e.button.button == SDL_BUTTON_LEFT) {
                    _dragging = true;
                    SDL_GetMouseState(&x, &y);
                    _drag_down = { x, y };
                    return true;
                }
            }
        }

        // Handle window drag logic
        if (_dragging && e.type == SDL_EVENT_MOUSE_MOTION) {
            SDL_GetGlobalMouseState(&x, &y);
            vec2 pos = { x - _drag_down.x, y - _drag_down.y };
            pos.y = std::max(pos.y, 0.0); // ensure menubar stays in monitor
            SDL_SetWindowPosition(_base.getWindow(), pos.x, pos.y);
            return true;
        }
    }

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
