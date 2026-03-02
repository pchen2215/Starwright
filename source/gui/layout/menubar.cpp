#include "menubar.h"
#include "gui/theme.h"
#include "gui/utility.h"

// =======================================================================================

void gui::lyt::menubar::init(const theme::data& th) {
    // Create base
    _base = tgui::Group::create();
    _base->setAutoLayout(tgui::AutoLayout::Top);
    _base->setHeight(HEIGHT);

    // Create menus
    _menus = tgui::MenuBar::create();
    {
        _menus->setAutoLayout(tgui::AutoLayout::Left);
        _menus->setMinimumSubMenuWidth(125);
        _menus->getRenderer()->setTextSize(13);

        // Create game menu
        _menus->addMenu("Game");
        {
            _menus->addMenuItem("-");
            _menus->addMenuItem("New Game");
            _menus->addMenuItem("-");
            _menus->addMenuItem("Load...");
            _menus->addMenuItem("Save");
            _menus->addMenuItem("Save As...");
            _menus->addMenuItem("-");
            _menus->addMenuItem("Settings");
            _menus->addMenuItem("Quit");
            _menus->addMenuItem("Exit");
            _menus->addMenuItem("-");
        }

        // Create character menu
        _menus->addMenu("Character");
        {

        }

        // Finalize
        _base->add(_menus);
    }

    // Create button wrapper
    auto button_wrapper = tgui::GrowHorizontalLayout::create();
    {
        button_wrapper->setAutoLayout(tgui::AutoLayout::Right);
        _base->add(button_wrapper);
    }

    // Create minimize button
    _minimize_button = tgui::Button::create();
    {
        _minimize_button->setIgnoreKeyEvents(true);
        _minimize_button->setWidth(50);
        _minimize_button->getRenderer()->setBorders(0);
        button_wrapper->add(_minimize_button);
    }

    // Create maximize button
    _maximize_button = tgui::Button::create();
    {
        _maximize_button->setIgnoreKeyEvents(true);
        _maximize_button->setWidth(50);
        _maximize_button->getRenderer()->setBorders(0);
        button_wrapper->add(_maximize_button);
    }

    // Create exit button
    _exit_button = tgui::Button::create();
    {
        _exit_button->setIgnoreKeyEvents(true);
        _exit_button->setWidth(50);
        _exit_button->getRenderer()->setBorders(0);
        auto r = _exit_button->getRenderer();
        r->setBackgroundColorHover(th[theme::CMP_EXIT_BUTTON]);
        r->setBackgroundColorDownHover(th[theme::CMP_EXIT_BUTTON_HEAVY]);
        button_wrapper->add(_exit_button);
    }
}

// =======================================================================================
