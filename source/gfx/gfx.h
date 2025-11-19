#ifndef __GFX_H
#define __GFX_H

// Lower-level headers
#include "color.h"
#include "renderer.h"
#include "rwindow.h"
#include "shapes.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

namespace gfx {

    /// <summary>
    /// Initializes the graphics system.
    /// </summary>
    void initialize();

    /// <summary>
    /// Shuts down the graphics system.
    /// </summary>
    void terminate();

    /// <summary>
    /// Sets the appearance of the mouse cursor.
    /// </summary>
    /// <param name="cursor">The appearance to set to.</param>
    void set_cursor(SDL_SystemCursor cursor);

    /// <summary>
    /// Converts a pixel value from the logical to actual value.
    /// </summary>
    /// <param name="r">The renderer to use for conversion.</param>
    /// <param name="l">The logical pixel value.</param>
    /// <returns>The actual pixel value accounting for DPI.</returns>
    template <typename T>
    T px_actual(renderer r, const T& l) { return l * r.dpi; }

    /// <summary>
    /// Converts a pixel value from the actual to logical value.
    /// </summary>
    /// <param name="r">The renderer to use for conversion.</param>
    /// <param name="a">The actual pixel value.</param>
    /// <returns>The logical pixel value accounting for DPI.</returns>
    template <typename T>
    T px_logical(renderer r, const T& a) { return a / r.dpi; }

}

#endif
