#ifndef __GFX_RWINDOW_H
#define __GFX_RWINDOW_H

// Lower-level headers
#include "renderer.h"

// External headers
#include <SDL3/SDL.h>

namespace gfx {

    /// <summary>
    /// gfx::rwindow wraps an SDL_Window pointer and is used by the graphics
    /// interface as a pass-by-value reference to the underlying window.
    /// </summary>
    struct rwindow {
        SDL_Window* base = nullptr;

        /// <summary>
        /// Retrieves the width of the window in actual pixels.
        /// </summary>
        /// <returns>The width of the window in actual pixels.</returns>
        uint16 width() const {
            int w = 0;
            SDL_GetWindowSizeInPixels(base, &w, nullptr);
            return (uint16)w;
        }

        /// <summary>
        /// Retrieves the height of the window in actual pixels.
        /// </summary>
        /// <returns>The height of the window in actual pixels.</returns>
        uint16 height() const {
            int h = 0;
            SDL_GetWindowSizeInPixels(base, nullptr, &h);
            return (uint16)h;
        }

        /// <summary>
        /// Checks if the window is maximized.
        /// </summary>
        /// <returns>true if the window is maximized, else false.</returns>
        bool is_maximized() const {
            auto flags = SDL_GetWindowFlags(base);
            return flags & SDL_WINDOW_MAXIMIZED;
        }

        /// <summary>
        /// Maximizes the window.
        /// </summary>
        void maximize() { SDL_MaximizeWindow(base); }

        /// <summary>
        /// Restores the window.
        /// </summary>
        void restore() { SDL_RestoreWindow(base); }

        /// <summary>
        /// Minimizes the window.
        /// </summary>
        void minimize() { SDL_MinimizeWindow(base); }

        /// <summary>
        /// Creates a renderer for the render window. The DPI will be set
        /// to a default value of x1.0 scaling.
        /// </summary>
        /// <returns>A struct wrapper for the renderer.</returns>
        renderer create_renderer() {
            SDL_Renderer* r = SDL_CreateRenderer(base, nullptr);
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
            return { r };
        }
    };

    /// <summary>
    /// Creates a render window.
    /// </summary>
    /// <param name="title">The title of the window.</param>
    /// <param name="w">The initial width of the window in actual pixels.</param>
    /// <param name="h">The initial height of the window in actual pixels.</param>
    /// <returns>A struct wrapper for the new main window.</returns>
    inline rwindow create_rwindow(const std::string& title, uint16 w, uint16 h) {
        rwindow window;
        constexpr uint64 FLAGS = SDL_WINDOW_BORDERLESS | SDL_WINDOW_RESIZABLE |
                                 SDL_WINDOW_HIGH_PIXEL_DENSITY;
        window.base = SDL_CreateWindow(title.c_str(), w, h, FLAGS);
        return window;
    }

    /// <summary>
    /// Destroys a render window and frees the managed resources.
    /// Should not be called if any renderers associated with the window
    /// have not already been destroyed first.
    /// </summary>
    /// <param name="w">The window to destroy.</param>
    inline void destroy_rwindow(rwindow w) { SDL_DestroyWindow(w.base); }

}

#endif
