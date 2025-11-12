#include "dockpanel.h"

void gui::lyt::dockpanel::set_side(tgui::AutoLayout side) {
    assert(side == tgui::AutoLayout::Left || side == tgui::AutoLayout::Right);
    wrapper->setAutoLayout(side);
    auto renderer = wrapper->getRenderer();
    if (side == tgui::AutoLayout::Left) {
        renderer->setPadding({ 0, 0, 5, 0 });
    } else renderer->setPadding({ 5, 0, 0, 0});
}

gui::lyt::dockpanel gui::lyt::create_dockpanel(tgui::AutoLayout side) {
    dockpanel dp;

    // Create wrapper for padding
    dp.wrapper = tgui::Panel::create();
    dp.wrapper->setWidth("25%");

    // Create panel
    dp.base = tgui::Panel::create(); {
        dp.wrapper->add(dp.base);
        auto renderer = dp.base->getRenderer();
        renderer->setBorders(1);
    }

    // Create container for docked windows
    dp.docked = tgui::TabContainer::create();
    dp.base->add(dp.docked);

    // Return
    dp.set_side(side);
    return dp;
}
