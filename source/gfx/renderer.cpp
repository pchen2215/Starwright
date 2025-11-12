#include "renderer.h"
#include "gfx.h" // for gfx::px_actual()

vec2 gfx::renderer::constrain(tgui::Panel::Ptr panel) {
    // Get panel positional data
    auto [x, y] = panel->getAbsolutePosition();
    auto [w, h] = panel->getSize();
    auto borders = panel->getRenderer()->getBorders();

    // Convert from logical to actual pixel values
    x = px_actual(*this, x + borders.getLeft());
    y = px_actual(*this, y + borders.getTop());
    w = px_actual(*this, w - borders.getLeftPlusRight());
    h = px_actual(*this, h - borders.getTopPlusBottom());

    // Assign viewport
    SDL_Rect viewport = { (int)std::round(x), (int)std::round(y),
                          (int)std::round(w), (int)std::round(h) };
    SDL_SetRenderViewport(base, &viewport);
    return { w, h };
}
