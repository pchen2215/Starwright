#include "menubar.h"

gui::lyt::menubar gui::lyt::create_menubar() {
    menubar mb;

    // Create wrapper
    mb.wrapper = tgui::Panel::create(); {
        mb.wrapper->setAutoLayout(tgui::AutoLayout::Top);
        mb.wrapper->setHeight(20);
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
    }

    // Create minimize button
    mb.minimize_button = tgui::Button::create(); {
        mb.minimize_button->setWidth(50);
        auto r = mb.minimize_button->getRenderer();
        r->setBorders(0);
    }

    // Create maximize button
    mb.maximize_button = tgui::Button::copy(mb.minimize_button);

    // Create exit button
    mb.exit_button = tgui::Button::copy(mb.minimize_button); {
        auto r = mb.exit_button->getRenderer();
        // TEMP find a way to access GUI theme properties instead of hardcoding
        r->setBackgroundColorHover({ 170, 60, 50, 255 }); // property: exitbutton
        r->setBackgroundColorDownHover({ 130, 20, 10, 255 }); // property: exitbutton heavy
        // TEMP
    }

    // Create buttons wrapper
    auto buttons = tgui::GrowHorizontalLayout::create(); {
        buttons->setAutoLayout(tgui::AutoLayout::Right);
        buttons->add(mb.minimize_button);
        buttons->add(mb.maximize_button);
        buttons->add(mb.exit_button);
        mb.wrapper->add(buttons);
    }

    // Return
    return mb;
}
