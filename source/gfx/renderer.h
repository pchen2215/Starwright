#ifndef __GFX_RENDERER_H
#define __GFX_RENDERER_H

// Lower-level headers
#include "color.h"

// Higher-level headers
#include "common/math/vec2.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gfx {

    /// <summary>
    /// gfx::renderer wraps an SDL_Renderer pointer along with custom renderer
    /// properties. It is used by the graphics interface as a pass-by-value
    /// reference for rendering uses.
    /// </summary>
    struct renderer {
        SDL_Renderer* base = nullptr;
        float dpi = 1;

        /// <summary>
        /// Sets the color for the renderer.
        /// </summary>
        /// <param name="r">The red-value.</param>
        /// <param name="g">The green-value.</param>
        /// <param name="b">The blue-value.</param>
        /// <param name="a">The alpha-value.</param>
        void set_color(uint8 r, uint8 g, uint8 b, uint8 a) {
            SDL_SetRenderDrawColor(base, r, g, b, a);
        }

        /// <summary>
        /// Sets the color for the renderer.
        /// </summary>
        /// <param name="c">The color.</param>
        void set_color(rgba c) { set_color(c.r, c.g, c.b, c.a); }

        /// <summary>
        /// Clears the renderer with the current render color.
        /// </summary>
        void clear() { SDL_RenderClear(base); }

        /// <summary>
        /// Clears the renderer with the specified color.
        /// </summary>
        /// <param name="r">The red-value.</param>
        /// <param name="g">The green-value.</param>
        /// <param name="b">The blue-value.</param>
        /// <param name="a">The alpha-value.</param>
        void clear(uint8 r, uint8 g, uint8 b, uint8 a) {
            set_color(r, g, b, a);
            clear();
        }

        /// <summary>
        /// Clears the renderer with the specified color.
        /// </summary>
        /// <param name="c">The color.</param>
        void clear(rgba c) { clear(c.r, c.g, c.b, c.a); }

        /// <summary>
        /// Constrains the renderer to the content area of a GUI panel.
        /// </summary>
        /// <param name="panel">A pointer to the panel.</param>
        /// <returns>A vec2 whose x and y element represent the width and
        /// height of the constrained area in logical pixels.</returns>
        vec2 constrain(tgui::Panel::Ptr panel);

        /// <summary>
        /// Unconstrains the renderer from its constraint.
        /// </summary>
        void unconstrain() { SDL_SetRenderViewport(base, nullptr); }

        /// <summary>
        /// Displays the content renderer to the renderer.
        /// </summary>
        void display() { SDL_RenderPresent(base); }

        /// <summary>
        /// Checks if the renderer is good for use.
        /// </summary>
        /// <returns>true if the renderer is good for use, else false.</returns>
        bool good() const { return base != nullptr && dpi != 0; }
    };

    /// <summary>
    /// Destroys a renderer and frees the managed resources.
    /// All renderers associated with a given window should be destroyed
    /// before attempting to destroy the window.
    /// </summary>
    /// <param name="r">The renderer to destroy.</param>
    inline void destroy_renderer(renderer r) { SDL_DestroyRenderer(r.base); }

}

#endif
