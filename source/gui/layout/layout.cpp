#include "layout.h"

void gui::Layout::create(gfx::rwindow window, gfx::renderer renderer) {
    // Link window and renderer to GUI
    assert(window.base != nullptr && renderer.base != nullptr);
    _base.setWindow(window.base, renderer.base);

    // Set up main wrapper
    _wrap_group = tgui::Group::create();
    _wrapper = tgui::Panel::create(); {
        _wrapper->add(_wrap_group);
        _base.add(_wrapper);
        auto r = _wrapper->getRenderer();
        // TEMP find a way to access GUI theme properties instead of hardcoding
        r->setBorderColor({ 40, 40, 40, 255 }); // property: base heavy
        // TEMP
        r->setBackgroundColor(tgui::Color::Transparent);
        toggle_window_border(!window.is_maximized());
    }

    // Set up menu bar and top bar
    _menubar = lyt::create_menubar();
    _top_bar = tgui::Panel::create(); {
        _top_bar->setAutoLayout(tgui::AutoLayout::Top);
        _top_bar->setHeight("15%");
    }

    // Set up dockpanel
    _dockpanel = lyt::create_dockpanel(tgui::AutoLayout::Left);

    // Set up viewport
    _viewport.create();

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

    // TEMP
    if (e.type == SDL_EVENT_KEY_DOWN) {
        if (e.key.scancode == SDL_SCANCODE_T) { toggle_dockpanel(); }
    }
    // TEMP

    /* TODO: implement all event handling related to the GUI... */

    return false;
}

void gui::Layout::display(gfx::renderer r) {
    _viewport.display(r);
    _base.draw();
}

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
