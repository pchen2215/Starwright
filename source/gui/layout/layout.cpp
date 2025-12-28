#include "layout.h"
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

    // Check for viewport input
    if (e.type == SDL_EVENT_KEY_DOWN) switch (e.key.scancode) {
        case SDL_SCANCODE_MINUS:
            _viewport.zoom_in(1);
            return true;
        case SDL_SCANCODE_EQUALS:
            _viewport.zoom_in(-1);
            return true;
        case SDL_SCANCODE_UP:
            _viewport.lock_off();
            _viewport.shift(0, 10 * _viewport.zoom_scaling());
            return true;
        case SDL_SCANCODE_DOWN:
            _viewport.lock_off();
            _viewport.shift(0, -10 * _viewport.zoom_scaling());
            return true;
        case SDL_SCANCODE_LEFT:
            _viewport.lock_off();
            _viewport.shift(-10 * _viewport.zoom_scaling(), 0);
            return true;
        case SDL_SCANCODE_RIGHT:
            _viewport.lock_off();
            _viewport.shift(10 * _viewport.zoom_scaling(), 0);
            return true;
        default: break;
    }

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
