#include "menubar.h"

static constexpr const tgui::Color MENUBAR_BG_COLOR = { 15, 15, 15, 255 };

gui::lyt::menubar gui::lyt::create_menubar() {
    menubar mb;

    // Create wrapper
    mb.wrapper = tgui::Panel::create(); {
        mb.wrapper->setAutoLayout(tgui::AutoLayout::Top);
        mb.wrapper->setHeight(20);
        auto renderer = mb.wrapper->getRenderer();
        renderer->setBackgroundColor(MENUBAR_BG_COLOR);
        renderer->setBorders({ 0, 0, 0, 1 });
    }

    // Create menus
    mb.menus = tgui::MenuBar::create(); {
        mb.wrapper->add(mb.menus);
        mb.menus->setAutoLayout(tgui::AutoLayout::Left);
        mb.menus->setMinimumSubMenuWidth(125);

        // Create game menu
        mb.menus->addMenu("Game"); {
            mb.menus->addMenuItem("-");
            mb.menus->addMenuItem("New Game");
            mb.menus->addMenuItem("-");
            mb.menus->addMenuItem("Load...");
            mb.menus->addMenuItem("Save");
            mb.menus->addMenuItem("Save As...");
            mb.menus->addMenuItem("-");
            mb.menus->addMenuItem("Settings");
            mb.menus->addMenuItem("Quit");
            mb.menus->addMenuItem("Exit");
            mb.menus->addMenuItem("-");
        }

        // Create character menu
        mb.menus->addMenu("Character");
        auto renderer = mb.menus->getRenderer();
        renderer->setBackgroundColor(MENUBAR_BG_COLOR);
        renderer->setSelectedBackgroundColor({ 60, 60, 60, 255 });
    }

    // Create minimize button
    mb.minimize_button = tgui::Button::create(); {
        mb.minimize_button->setWidth(50);
        auto renderer = mb.minimize_button->getRenderer();
        renderer->setBackgroundColor(MENUBAR_BG_COLOR);
    }

    // Create maximize button
    mb.maximize_button = tgui::Button::create(); {
        mb.maximize_button->setWidth(50);
        auto renderer = mb.maximize_button->getRenderer();
        renderer->setBackgroundColor(MENUBAR_BG_COLOR);
    }

    // Create close button
    mb.close_button = tgui::Button::create(); {
        mb.close_button->setWidth(50);
        auto renderer = mb.close_button->getRenderer();
        renderer->setBackgroundColor(MENUBAR_BG_COLOR);
        renderer->setBackgroundColorHover({ 170, 50, 40, 255 });
        renderer->setBackgroundColorDownHover({ 140, 20, 10, 255 });
    }

    // Create buttons wrapper
    auto buttons = tgui::GrowHorizontalLayout::create(); {
        buttons->setAutoLayout(tgui::AutoLayout::Right);
        buttons->add(mb.minimize_button);
        buttons->add(mb.maximize_button);
        buttons->add(mb.close_button);
        mb.wrapper->add(buttons);
    }

    // Return
    return mb;
}
