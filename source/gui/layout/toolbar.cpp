#include "toolbar.h"
#include "game.h"

void gui::lyt::Toolbar::create() {
    // Create wrapper
    wrapper = tgui::Panel::create(); {
        wrapper->setAutoLayout(tgui::AutoLayout::Top);
        wrapper->setHeight(HEIGHT);
        auto r = wrapper->getRenderer();
        r->setPadding({ 0, 0, 0, 5 });
    }

    // Create right layout
    auto layout_r = tgui::GrowHorizontalLayout::create(); {
        layout_r->setAutoLayout(tgui::AutoLayout::Right);
        layout_r->setHeight(40);
        auto r = layout_r->getRenderer();
        r->setSpaceBetweenWidgets(2);
        wrapper->add(layout_r);
    }

    // Create clock
    _clock.create();
    layout_r->add(_clock.wrapper);
}

void gui::lyt::Toolbar::update(const Game& game, const Inspector& ins) {
    _clock.update(game, ins);
}
