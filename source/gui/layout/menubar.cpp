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
    }
    _base->add(_menus);

    // Create buttons
    _buttons.init(th, true, true, true);
    _buttons->setAutoLayout(tgui::AutoLayout::Right);
    _base->add(_buttons);
}

// =======================================================================================
