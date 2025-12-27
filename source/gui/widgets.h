#ifndef __GUI_WIDGETS_H
#define __GUI_WIDGETS_H

// Higher-level headers
#include "gfx/color.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::wdgt {
    
    /// <summary>
    /// Creates and sets up a default subwindow widget for the GUI.
    /// </summary>
    /// <param name="t">The title of the subwindow.</param>
    /// <returns>A pointer to the created subwindow widget.</returns>
    tgui::ChildWindow::Ptr create_subwindow(const std::string& title = "");

    /// <summary>
    /// Creates and sets up a clickable hyperlink widget for the GUI.
    /// </summary>
    /// <param name="text">The text of the hyperlink.</param>
    /// <param name="c1">The base text color of the hyperlink.</param>
    /// <param name="c2">The text color of the hyperlink when pressed.</param>
    /// <returns>A pointer to the created hyperlink widget.</returns>
    tgui::Label::Ptr create_hyperlink(const std::string& text, gfx::rgba c1, gfx::rgba c2);

}

#endif
