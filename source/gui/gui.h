#ifndef __GUI_H
#define __GUI_H

// =======================================================================================

#include "gfx/gfx.h"
#include <SDL3/SDL.h>

namespace gui {

// =======================================================================================
// CONSTANTS
// =======================================================================================

    inline f32 FONT_SIZE = 18;
    inline f32 MMC_BUTTON_WIDTH = 100;
    inline f32 MMC_WIDTH = MMC_BUTTON_WIDTH * 3;

// =======================================================================================
// INITIALIZATION AND DEINITIALIZATION
// =======================================================================================

    /// <summary>
    /// Initializes the GUI.
    /// </summary>
    /// <param name="win">The window to use.</param>
    /// <param name="rnd">The renderer to use.</param>
    void init(const gfx::winpt win, gfx::renderer rnd);

    /// <summary>
    /// Deinitializes the GUI.
    /// </summary>
    void deinit();

// =======================================================================================
// RUNTIME FUNCTIONALITY
// =======================================================================================

    /// <summary>
    /// Passes an event to the GUI.
    /// </summary>
    /// <param name="e">The event.</param>
    void handle_event(const SDL_Event& e);

    /// <summary>
    /// Begins preparing a new GUI frame.
    /// </summary>
    /// <param name="win">The window.</param>
    void begin_frame(const gfx::winpt win);

    /// <summary>
    /// Displays the GUI frame.
    /// </summary>
    /// <param name="rnd">The renderer to use.</param>
    void display(gfx::renderer rnd);

// =======================================================================================
// CONFIGURATION
// =======================================================================================

    void apply_theme();

    /// <summary>
    /// Sets the default font used by the GUI.
    /// </summary>
    /// <param name="ttf">The filename of the .ttf file for the font.</param>
    void set_font(const std::string& ttf);

    /// <summary>
    /// Sets the DPI scaling used by the GUI. The provided value must be nonzero and
    /// positive.
    /// </summary>
    /// <param name="dpi">The DPI.</param>
    void set_dpi(const f32 dpi);

}

// =======================================================================================
#endif
