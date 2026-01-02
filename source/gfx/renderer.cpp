#include "renderer.h"
#include "gfx.h" // For gfx::px_actual()

vec2 gfx::renderer::constrain(tgui::Panel::Ptr panel) {
    // Get panel positional data
    auto borders = panel->getRenderer()->getBorders();
    auto [x, y] = panel->getAbsolutePosition(borders.getOffset());
    auto [w, h] = panel->getInnerSize();

    // Convert from logical to actual pixel values
    x = px_actual(*this, x);
    y = px_actual(*this, y);
    w = px_actual(*this, w);
    h = px_actual(*this, h);

    // Assign viewport
    SDL_Rect viewport = { (int)std::round(x), (int)std::round(y),
                          (int)std::round(w), (int)std::round(h) };
    SDL_SetRenderViewport(base, &viewport);
    return { w, h };
}
