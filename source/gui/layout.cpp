#include "layout.h"

/// <summary>
/// Creates and sets up the menu bar.
/// </summary>
/// <returns>A pointer to the created menu bar.</returns>
static tgui::Panel::Ptr setup_menu_bar() {
    auto menu_bar = tgui::Panel::create();
    menu_bar->setHeight(50);

    // TEMP
    menu_bar->getRenderer()->setBackgroundColor({ 15, 30, 15, 255 });
    // TEMP

    return menu_bar;
}

/// <summary>
/// Creates and sets up the top bar.
/// </summary>
/// <returns>A pointer to the created top bar.</returns>
static tgui::Panel::Ptr setup_top_bar() {
    auto top_bar = tgui::Panel::create();
    top_bar->setHeight(50);

    // TEMP
    top_bar->getRenderer()->setBackgroundColor({ 30, 15, 15, 255 });
    // TEMP

    return top_bar;
}

/// <summary>
/// Creates and sets up a dockpanel. The logic relating to
/// alignment (left/right) must be handled after creating the
/// panel.
/// </summary>
/// <returns>A pointer to the created dockpanel.</returns>
static tgui::Panel::Ptr setup_dockpanel() {
    auto dockpanel = tgui::Panel::create();
    dockpanel->setWidth("25%");

    // TEMP
    dockpanel->getRenderer()->setBackgroundColor({ 15, 15, 30, 255 });
    // TEMP

    return dockpanel;
}

void gui::setup(gfx::rwindow window, gfx::renderer renderer, layout& layout) {
    // Link window and renderer to GUI
    assert(window.base != nullptr && renderer.base != nullptr);
    layout.base.setWindow(window.base, renderer.base);

    // Create main wrapper panel
    auto wrapper = tgui::Panel::create();
    wrapper->getRenderer()->setBorders(1);
    wrapper->getRenderer()->setBackgroundColor(tgui::Color::Transparent);
    layout.base.add(wrapper, layout::WRAPPER);

    // Set up menu bar and top bar
    layout.menu_bar = setup_menu_bar();
    layout.top_bar = setup_top_bar();

    // Set up wrapper for menu bar and top bar
    auto upper_wrapper = tgui::GrowVerticalLayout::create();
    upper_wrapper->setAutoLayout(tgui::AutoLayout::Top);
    upper_wrapper->add(layout.menu_bar, layout::MENUBAR);
    upper_wrapper->add(layout.top_bar, layout::TOPBAR);

    // Set up dockpanel and viewport
    layout.dockpanel = setup_dockpanel();
    layout.dockpanel->setAutoLayout(tgui::AutoLayout::Left);
    layout.viewport = tgui::Panel::create();
    layout.viewport->setAutoLayout(tgui::AutoLayout::Fill);
    layout.viewport->getRenderer()->setBackgroundColor(tgui::Color::Transparent);

    // Attach widgets to main wrapper
    wrapper->add(upper_wrapper);
    wrapper->add(layout.dockpanel, layout::DOCKPANEL);
    wrapper->add(layout.viewport, layout::VIEWPORT);
}
