#include "toolbar.h"

gui::lyt::toolbar gui::lyt::toolbar::create() {
    toolbar tb;

    // Create wrapper
    tb.wrapper = tgui::Panel::create(); {
        tb.wrapper->setAutoLayout(tgui::AutoLayout::Top);
        tb.wrapper->setHeight(45);
        auto r = tb.wrapper->getRenderer();
        r->setPadding({ 0, 0, 0, 5 });
    }

    // Create right layout
    auto layout_r = tgui::GrowHorizontalLayout::create(); {
        layout_r->setAutoLayout(tgui::AutoLayout::Right);
        layout_r->setHeight(40);
        auto r = layout_r->getRenderer();
        r->setSpaceBetweenWidgets(2);
        tb.wrapper->add(layout_r);
    }

    // Create clock
    tb.clock.create();
    layout_r->add(tb.clock.wrapper);

    // Return
    return tb;
}

void gui::lyt::toolbar::update(const Inspector& ins) {
    clock.update(ins);
}
