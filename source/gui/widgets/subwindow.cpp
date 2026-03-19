#include "subwindow.h"
#include "gui/theme.h"
#include "gui/utility.h"

// =======================================================================================

void gui::widget::subwindow::init(const theme::data& th) {
    // Create base
    _base = tgui::Panel::create();
    _base->setSize(_w, _h);
    _base->getRenderer()->setBorders({ 1, 1, 1, 1 });

    // Create title bar
    _title_bar = tgui::Group::create();
    _title_bar->setAutoLayout(tgui::AutoLayout::Top);
    _title_bar->setHeight(TITLE_BAR_HEIGHT);
    _base->add(_title_bar);

    // Create title
    _title = tgui::Label::create();
    _title->setAutoLayout(tgui::AutoLayout::Fill);
    _title->getRenderer()->setPadding({ 2, 0, 0, 0 });
    _title_bar->add(_title);

    // Create MMC buttons
    _mmc.init(th, true, false, true);
    _mmc->setAutoLayout(tgui::AutoLayout::Right);
    _title_bar->add(_mmc);

    // Bring window to front of GUI when clicked
    _base->onMousePress([this]() {
        this->_base->getParentGui()->moveWidgetToFront(this->_base);
    });

    // Collapse window when minimized
    _mmc.on_minimize([this]() {
        this->set_collapse(!this->_collapsed);
    });
}

// =======================================================================================
