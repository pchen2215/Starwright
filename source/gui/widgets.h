#ifndef __GUI_WIDGETS_H
#define __GUI_WIDGETS_H

// Same-directory headers
#include "theme.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {
    namespace wdgt {

        /// <summary>
        /// Creates and sets up a default subwindow widget for the GUI.
        /// </summary>
        /// <param name="t">The title of the subwindow.</param>
        /// <returns>A pointer to the created subwindow widget.</returns>
        tgui::ChildWindow::Ptr create_subwindow(const std::string& title= "");

        /// <summary>
        /// Creates and sets up a clickable hyperlink widget for the GUI.
        /// </summary>
        /// <param name="th">The theme to use.</param>
        /// <param name="text">The text of the hyperlink.</param>
        /// <returns>A pointer to the created hyperlink widget.</returns>
        tgui::Label::Ptr create_hyperlink(theme th, const std::string& text = "");

    }
}

#endif
