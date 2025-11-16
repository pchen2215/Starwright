#include "layout.h"

/// <summary>
/// Creates and sets up the top bar.
/// </summary>
/// <returns>A pointer to the created top bar.</returns>
static tgui::Panel::Ptr setup_top_bar() {
    auto top_bar = tgui::Panel::create();
    top_bar->setAutoLayout(tgui::AutoLayout::Top);
    top_bar->setHeight("15%");
    return top_bar;
}

void gui::Layout::create(gfx::rwindow window, gfx::renderer renderer) {
    // Link window and renderer to GUI
    assert(window.base != nullptr && renderer.base != nullptr);
    _base.setWindow(window.base, renderer.base);

    // Set up menu bar and top bar
    _menubar = lyt::create_menubar();
    _top_bar = setup_top_bar();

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
        auto renderer = _lower_wrapper->getRenderer();
        renderer->setPadding(5);
    }

    // Set up window wrapper for border
    _window_wrapper = tgui::Panel::create(); {
        auto renderer = _window_wrapper->getRenderer();
        renderer->setBorders(2);
        renderer->setBorderColor({ 35, 35, 35, 255 });
        renderer->setBackgroundColor(tgui::Color::Transparent);
    }

    // Attach widgets to GUI
    toggle_window_border(!window.is_maximized());
}

bool gui::Layout::handle_event(const SDL_Event& e) {
    _base.handleEvent(e);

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
    _base.removeAllWidgets();
    _window_wrapper->removeAllWidgets();

    // Display border
    if (on) {
        _base.add(_window_wrapper);
        _window_wrapper->add(_menubar.wrapper);
        _window_wrapper->add(_lower_wrapper);
    // Hide border
    } else {
        _base.add(_menubar.wrapper);
        _base.add(_lower_wrapper);
    }
}
