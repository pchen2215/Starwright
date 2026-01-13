#include "toolbar.h"
#include "game.h"

void gui::lyt::Toolbar::create() {
    // Create base
    base = tgui::Panel::create(); {
        base->setAutoLayout(tgui::AutoLayout::Top);
        base->setHeight(HEIGHT);
        base->getRenderer()->setPadding({ 0, 0, 0, 5 });
    }

    // Create right layout
    auto layout_r = tgui::GrowHorizontalLayout::create(); {
        layout_r->setAutoLayout(tgui::AutoLayout::Right);
        layout_r->setHeight("100%");
        layout_r->getRenderer()->setSpaceBetweenWidgets(2);
        base->add(layout_r);
    }

    // Create clock
    _clock.create();
    layout_r->add(_clock.wrapper);
}

void gui::lyt::Toolbar::update(const Game& game, const Inspector& ins) {
    _clock.update(game, ins);
}
