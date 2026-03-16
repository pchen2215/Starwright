#include "window_buttons.h"
#include "gui/theme.h"

// =======================================================================================

void gui::widget::window_buttons::init(const theme::data& th, const bool min,
                                       const bool max, const bool close) {
    _base = tgui::HorizontalLayout::create();
    f32 width = 0;

    // Create minimize button
    if (min) {
        _minimize = tgui::Button::create();
        _minimize->setIgnoreKeyEvents(true);
        _minimize->getRenderer()->setBorders(0);
        width += 50;
        _base->add(_minimize);
    }

    // Create maximize button
    if (max) {
        _maximize = tgui::Button::create();
        _maximize->setIgnoreKeyEvents(true);
        _maximize->getRenderer()->setBorders(0);
        width += 50;
        _base->add(_maximize);
    }

    // Create close button
    if (close) {
        _close = tgui::Button::create();
        _close->setIgnoreKeyEvents(true);
        auto r = _close->getRenderer();
        r->setBorders(0);
        r->setBackgroundColorHover(th[theme::CMP_EXIT_BUTTON]);
        r->setBackgroundColorDownHover(th[theme::CMP_EXIT_BUTTON_HEAVY]);
        width += 50;
        _base->add(_close);
    }

    // Set final width
    _base->setWidth(width);
}

// =======================================================================================
