#ifndef __GUI_H
#define __GUI_H

// Same-directory headers
#include "binder.h"
#include "layout/layout.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {

    /// <summary>
    /// Sets the theme for the GUI. The theme should be set before
    /// attempting to create() a GUI layout.
    /// </summary>
    /// <param name="file">The file containing the theme.</param>
    inline void set_theme(const std::string& file) {
        tgui::Theme theme(file);
        theme.setDefault(file);
    }

}

#endif
