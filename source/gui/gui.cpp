#include "gui.h"

bool gui::handle_event(layout& layout, const SDL_Event& e) {
    layout.base.handleEvent(e);

    /* TODO: other stuff (opening tabs, docking tabs, etc) */

    return false;
}

void gui::update_viewport(const layout& layout, Viewport& viewport) {
    auto [w_begin, h_begin] = layout.viewport->getAbsolutePosition();
    auto [w, h] = layout.viewport->getSize();
    viewport.set_screen_properties(w_begin, w, h_begin, h);
}
