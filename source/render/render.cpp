#include "render.h"

void render::clear(sf::RenderWindow& window, uint8 r, uint8 g, uint8 b, uint8 a) {
    window.clear({ r, g, b, a });
}

void render::clear(sf::RenderWindow& window, color::rgba color) {
    window.clear({ color.r, color.g, color.b, color.a });
}
