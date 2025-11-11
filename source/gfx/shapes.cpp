#include "shapes.h"
#include "gfx.h"

void gfx::render_circle(renderer renderer, vec2 c, float r) {
    assert(renderer.base != nullptr && renderer.dpi != 0);

    // Adjust for DPI
    c = px_actual(renderer, c);
    r = px_actual(renderer, r);

    for (int y = -r; y <= (int)r; ++y) {
        int x = static_cast<int>(std::round(std::sqrt(r * r - y * y)));
        SDL_RenderLine(renderer.base, c.x - x, c.y + y, c.x + x, c.y + y);
    }
}
