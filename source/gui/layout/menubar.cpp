#include "menubar.h"

gui::lyt::menubar gui::lyt::menubar::create(const theme& th) {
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
        auto r = mb.menus->getRenderer();
        r->setTextSize(13);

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
        mb.minimize_button->setIgnoreKeyEvents(true);
        mb.minimize_button->setWidth(50);
        auto r = mb.minimize_button->getRenderer();
        r->setBorders(0);
    }

    // Create maximize button
    mb.maximize_button = tgui::Button::copy(mb.minimize_button);
    mb.maximize_button->setIgnoreKeyEvents(true);

    // Create exit button
    mb.exit_button = tgui::Button::copy(mb.minimize_button); {
        mb.exit_button->setIgnoreKeyEvents(true);
        auto r = mb.exit_button->getRenderer();
        r->setBackgroundColorHover(th.exit_button);
        r->setBackgroundColorDownHover(th.exit_button_heavy);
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
