#include "layout.h"

/// <summary>
/// Creates and sets up the top bar.
/// </summary>
/// <returns>A pointer to the created top bar.</returns>
static tgui::Panel::Ptr setup_top_bar() {
    auto top_bar = tgui::Panel::create();
    top_bar->setHeight(60);
    return top_bar;
}

void gui::setup(gfx::rwindow window, gfx::renderer renderer, layout& layout) {
    // Link window and renderer to GUI
    assert(window.base != nullptr && renderer.base != nullptr);
    layout.base.setWindow(window.base, renderer.base);

    // Set up menu bar and top bar
    layout.menubar = lyt::create_menubar();
    layout.top_bar = setup_top_bar();

    // Set up wrapper for menu bar and top bar
    layout.upper_wrapper = tgui::GrowVerticalLayout::create(); {
        layout.upper_wrapper->setAutoLayout(tgui::AutoLayout::Top);
        layout.upper_wrapper->add(layout.menubar.wrapper);
        layout.upper_wrapper->add(layout.top_bar);
    }

    // Set up dockpanel
    layout.dockpanel = lyt::create_dockpanel(tgui::AutoLayout::Left);

    // Set up viewport
    layout.viewport = tgui::Panel::create(); {
        layout.viewport->setAutoLayout(tgui::AutoLayout::Fill);
        auto renderer = layout.viewport->getRenderer();
        renderer->setBorders(1);
        renderer->setBackgroundColor(tgui::Color::Transparent);
    }

    // Set up wrapper for dockpanel and viewport
    layout.lower_wrapper = tgui::Group::create(); {
        layout.lower_wrapper->setAutoLayout(tgui::AutoLayout::Fill);
        layout.lower_wrapper->add(layout.dockpanel.wrapper);
        layout.lower_wrapper->add(layout.viewport);
        auto renderer = layout.lower_wrapper->getRenderer();
        renderer->setPadding(5);
    }

    // Attach widgets to GUI
    layout.base.add(layout.upper_wrapper);
    layout.base.add(layout.lower_wrapper);
}
