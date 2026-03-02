#include "menubar.h"
#include "gui/theme.h"

gui::lyt::menubar gui::lyt::menubar::create(const theme::data& th) {
    menubar mb;

    // Create base
    mb.base = tgui::Group::create(); {
        mb.base->setAutoLayout(tgui::AutoLayout::Top);
        mb.base->setHeight(HEIGHT);
    }

    // Create menus
    mb.menus = tgui::MenuBar::create(); {
        mb.menus->setAutoLayout(tgui::AutoLayout::Left);
        mb.menus->setMinimumSubMenuWidth(125);
        mb.menus->getRenderer()->setTextSize(13);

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
        mb.menus->addMenu("Character"); {

        }

        // Finalize
        mb.base->add(mb.menus);
    }

    // Create button wrapper
    auto button_wrapper = tgui::GrowHorizontalLayout::create(); {
        button_wrapper->setAutoLayout(tgui::AutoLayout::Right);
        mb.base->add(button_wrapper);
    }

    // Create minimize button
    mb.minimize_button = tgui::Button::create(); {
        mb.minimize_button->setIgnoreKeyEvents(true);
        mb.minimize_button->setWidth(50);
        mb.minimize_button->getRenderer()->setBorders(0);
        button_wrapper->add(mb.minimize_button);
    }

    // Create maximize button
    mb.maximize_button = tgui::Button::create(); {
        mb.maximize_button->setIgnoreKeyEvents(true);
        mb.maximize_button->setWidth(50);
        mb.maximize_button->getRenderer()->setBorders(0);
        button_wrapper->add(mb.maximize_button);
    }

    // Create exit button
    mb.exit_button = tgui::Button::create(); {
        mb.exit_button->setIgnoreKeyEvents(true);
        mb.exit_button->setWidth(50);
        mb.exit_button->getRenderer()->setBorders(0);
        auto r = mb.exit_button->getRenderer();
        r->setBackgroundColorHover(th[theme::CMP_EXIT_BUTTON]);
        r->setBackgroundColorDownHover(th[theme::CMP_EXIT_BUTTON_HEAVY]);
        button_wrapper->add(mb.exit_button);
    }

    // Return
    return mb;
}
