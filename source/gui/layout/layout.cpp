#include "layout.h"

/// <summary>
/// Creates and sets up the menu bar.
/// </summary>
/// <returns>A pointer to the created menu bar.</returns>
static tgui::Panel::Ptr setup_menu_bar() {
    auto menu_bar = tgui::Panel::create();
    menu_bar->setHeight(30);

    // TEMP
    // menu_bar->getRenderer()->setBackgroundColor({ 15, 30, 15, 255 });
    // TEMP

    return menu_bar;
}

/// <summary>
/// Creates and sets up the top bar.
/// </summary>
/// <returns>A pointer to the created top bar.</returns>
static tgui::Panel::Ptr setup_top_bar() {
    auto top_bar = tgui::Panel::create();
    top_bar->setHeight(60);

    // TEMP
    // top_bar->getRenderer()->setBackgroundColor({ 30, 15, 15, 255 });
    // TEMP

    return top_bar;
}

void gui::setup(gfx::rwindow window, gfx::renderer renderer, layout& layout) {
    // Link window and renderer to GUI
    assert(window.base != nullptr && renderer.base != nullptr);
    layout.base.setWindow(window.base, renderer.base);

    // Set up menu bar and top bar
    layout.menu_bar = setup_menu_bar();
    layout.top_bar = setup_top_bar();

    // Set up wrapper for menu bar and top bar
    auto upper_wrapper = tgui::GrowVerticalLayout::create(); {
        upper_wrapper->setAutoLayout(tgui::AutoLayout::Top);
        upper_wrapper->add(layout.menu_bar, layout::MENUBAR);
        upper_wrapper->add(layout.top_bar, layout::TOPBAR);
    }

    // Set up dockpanel
    layout.dockpanel = lyt::create_dockpanel(tgui::AutoLayout::Left);

    // Set up viewport
    layout.viewport = tgui::Panel::create(); {
        layout.viewport->setAutoLayout(tgui::AutoLayout::Fill);
        auto renderer = layout.viewport->getRenderer();
        renderer->setBorders(1);
        renderer->setBackgroundColor({ 10, 10, 10, 255 });
    }

    // Set up wrapper for dockpanel and viewport
    auto lower_wrapper = tgui::Panel::create(); {
        lower_wrapper->setAutoLayout(tgui::AutoLayout::Fill);
        lower_wrapper->add(layout.dockpanel.wrapper, layout::DOCKPANEL);
        lower_wrapper->add(layout.viewport, layout::VIEWPORT);
        auto renderer = lower_wrapper->getRenderer();
        renderer->setPadding(5);
    }

    // Attach widgets to GUI
    layout.base.add(upper_wrapper, layout::UPPER_WRAPPER);
    layout.base.add(lower_wrapper, layout::LOWER_WRAPPER);
}
