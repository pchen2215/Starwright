#include "gui.h"

bool gui::handle_event(layout& layout, const SDL_Event& e) {
    layout.base.handleEvent(e);

    /* TODO: other stuff (opening tabs, docking tabs, etc) */

    return false;
}
