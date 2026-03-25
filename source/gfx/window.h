#ifndef __GFX_WINDOW_H
#define __GFX_WINDOW_H

// =======================================================================================

#include "renderer.h"

struct SDL_Window;

namespace gfx {

    using winpt = SDL_Window*;

// =======================================================================================
// WINDOW CREATION AND DESTRUCTION
// =======================================================================================

    /// <summary>
    /// Creates a window.
    /// </summary>
    /// <param name="title">The title of the window.</param>
    /// <param name="w">The pixel width.</param>
    /// <param name="h">The pixel height.</param>
    /// <returns>The window.</returns>
    winpt create_window(const std::string& title, const i32 w, const i32 h);

    /// <summary>
    /// Destroys a window. Any associated renderers must be destroyed before
    /// destroying the window.
    /// </summary>
    /// <param name="win">The window.</param>
    void destroy_window(winpt win);

    /// <summary>
    /// Creates a renderer for the specified window.
    /// </summary>
    /// <param name="win">The window.</param>
    /// <returns>The renderer.</returns>
    renderer create_renderer(winpt win);

// =======================================================================================
// OBSERVERS
// =======================================================================================

    /// <summary>
    /// Checks if the window is minimized.
    /// </summary>
    /// <param name="win">The window.</param>
    /// <returns>true if the window is minimized, else false.</returns>
    bool win_is_minimized(winpt win);

    /// <summary>
    /// Checks if the window is maximized.
    /// </summary>
    /// <param name="win">The window.</param>
    /// <returns>true if the window is maximized, else false.</returns>
    bool win_is_maximized(winpt win);

// =======================================================================================
// SIZING AND POSITION
// =======================================================================================

    /// <summary>
    /// Sets the window position.
    /// </summary>
    /// <param name="win">The window.</param>
    /// <param name="x">The x-position.</param>
    /// <param name="y">The y-position.</param>
    void win_set_position(winpt win, const i32 x, const i32 y);

    /// <summary>
    /// Sets the window size.
    /// </summary>
    /// <param name="win">The window.</param>
    /// <param name="w">The pixel width.</param>
    /// <param name="h">The pixel height.</param>
    void win_set_size(winpt win, const i32 w, const i32 h);

    /// <summary>
    /// Minimizes the specified window.
    /// </summary>
    /// <param name="win">The window.</param>
    void win_minimize(winpt win);

    /// <summary>
    /// Maximizes the specified window.
    /// </summary>
    /// <param name="win">The window.</param>
    void win_maximize(winpt win);

    /// <summary>
    /// Restores the specified window.
    /// </summary>
    /// <param name="id">The window.</param>
    void win_restore(winpt win);

}

// =======================================================================================
#endif
