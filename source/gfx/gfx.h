#ifndef __GFX_H
#define __GFX_H

// =======================================================================================

#include "color.h"
#include "renderer.h"
#include "window.h"
#include "shapes.h"

namespace gfx {

// =======================================================================================
// INITIALIZATION AND SHUTDOWN
// =======================================================================================

    /// <summary>
    /// Initializes the graphics system.
    /// </summary>
    void init();

    /// <summary>
    /// Shuts down the graphics system.
    /// </summary>
    void deinit();

// =======================================================================================
// UTILITY FUNCTIONS
// =======================================================================================

    /// <summary>
    /// Converts a pixel value from the logical to actual value.
    /// </summary>
    /// <param name="r">The renderer to use for conversion.</param>
    /// <param name="l">The logical pixel value.</param>
    /// <returns>The actual pixel value accounting for DPI.</returns>
    template <typename T>
    T px_actual(renderer r, const T& l) {
        return l * r.dpi;
    }

    /// <summary>
    /// Converts a pixel value from the actual to logical value.
    /// </summary>
    /// <param name="r">The renderer to use for conversion.</param>
    /// <param name="a">The actual pixel value.</param>
    /// <returns>The logical pixel value accounting for DPI.</returns>
    template <typename T>
    T px_logical(renderer r, const T& a) {
        return a / r.dpi;
    }

}

// =======================================================================================
#endif
