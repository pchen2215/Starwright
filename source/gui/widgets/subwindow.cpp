#include "subwindow.h"
#include "gui/theme.h"
#include "gui/utility.h"

// =======================================================================================

void gui::widget::subwindow::init(const theme::data& th) {
    _base = tgui::Panel::create();
    {
        _base->setSize(_w, _h);
        _base->getRenderer()->setBorders({ 1, 1, 1, 1 });
    }

    // Create title bar
    _title_bar = tgui::Group::create();
    {
        _title_bar->setAutoLayout(tgui::AutoLayout::Top);
        _title_bar->setHeight(TITLE_BAR_HEIGHT);
    }
    _base->add(_title_bar);

    // Create title panel
    tgui::Panel::Ptr title_panel = tgui::Panel::create();

    // Create title
    _title = tgui::Label::create();
    {
        _title->setAutoLayout(tgui::AutoLayout::Fill);
        _title->getRenderer()->setPadding({ 2, 0, 0, 0 });
    }
    _title_bar->add(_title);

    // Create buttons
    _buttons.init(th, true, false, true);
    _buttons->setAutoLayout(tgui::AutoLayout::Right);
    _title_bar->add(_buttons);

    // Set callbacks
    _base->onMousePress([this]() {
        tgui::BackendGui& gui = *this->_base->getParentGui();
        gui.moveWidgetToFront(this->_base);
    });
    _buttons.on_minimize([this]() {
        this->set_collapse(!this->_collapsed);
    });
    _buttons.on_close([this]() {
        this->_base->remove(this->_content);
        this->_content = nullptr;
    });
}

// =======================================================================================
