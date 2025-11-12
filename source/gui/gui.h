#ifndef __GUI_H
#define __GUI_H

// Same-directory headers
#include "layout/layout.h"
#include "viewport.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {

    /// <summary>
    /// Sets the theme for the GUI. The theme should be set before
    /// attempting to construct the GUI layout.
    /// </summary>
    /// <param name="file">The file containing the theme.</param>
    inline void set_theme(const std::string& file) {
        tgui::Theme theme(file);
        theme.setDefault(file);
    }

    /// <summary>
    /// Passes an SDL event to the provided GUI and processes it, if possible.
    /// </summary>
    /// <param name="layout">The GUI layout to pass the event to.</param>
    /// <param name="e">The SDL event.</param>
    /// <returns>true if the event was consumed, else false.</returns>
    bool handle_event(layout& layout, const SDL_Event& e);

    /// <summary>
    /// Updates the screen properties of a viewport in the GUI layout.
    /// </summary>
    /// <param name="layout">The GUI layout containing the viewport.</param>
    /// <param name="viewport">The viewport.</param>
    void update_viewport(const layout& layout, Viewport& viewport);

}

#endif
