#include "dockpanel.h"

void gui::lyt::dockpanel::set_side(tgui::AutoLayout side) {
    assert(side == tgui::AutoLayout::Left || side == tgui::AutoLayout::Right);
    base->setAutoLayout(side);
    auto r = base->getRenderer();
    if (side == tgui::AutoLayout::Left) {
        r->setPadding({ 0, 0, 5, 0 });
    } else r->setPadding({ 5, 0, 0, 0});
}

gui::lyt::dockpanel gui::lyt::dockpanel::create(tgui::AutoLayout side) {
    dockpanel dp;

    // Create base
    dp.base = tgui::Panel::create();
    dp.base->setWidth("25%");

    // Create panel
    dp.panel = tgui::Panel::create(); {
        dp.panel->getRenderer()->setBorders(1);
        dp.base->add(dp.panel);
    }

    // Create container for docked windows
    dp.docked = tgui::TabContainer::create();
    dp.panel->add(dp.docked);

    // Return
    dp.set_side(side);
    return dp;
}
