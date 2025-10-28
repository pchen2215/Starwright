#ifndef __GFX_H
#define __GFX_H

// Same-directory headers
#include "render.h"

// Other-directory headers
#include "game/game_window.h"
#include "utils/color.h"

// External headers
#include <SFML/Graphics.hpp>

namespace gfx {

    /// <summary>
    /// Initializes the graphics system.
    /// </summary>
    /// <param name="window">The window to render to.</param>
    void initialize(GameWindow& window);

}

#endif
