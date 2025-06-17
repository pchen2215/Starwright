#ifndef __RENDER_H
#define __RENDER_H

#include "shapes.h"
#include "utils/color.h"
#include <SFML/Graphics.hpp>

namespace render {

    /// <summary>
    /// Clears a window with a color.
    /// </summary>
    /// <param name="window">The window.</param>
    /// <param name="r">The red-value of the color.</param>
    /// <param name="g">The green-value of the color.</param>
    /// <param name="b">The blue-value of the color.</param>
    /// <param name="a">The alpha-value of the color.</param>
    void clear(sf::RenderWindow& window, uint8 r, uint8 g, uint8 b, uint8 a);

    /// <summary>
    /// Clears a window with a color.
    /// </summary>
    /// <param name="window">The window.</param>
    /// <param name="color">The color.</param>
    void clear(sf::RenderWindow& window, color::rgba color);

}

#endif
