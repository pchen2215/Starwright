#ifndef __GUI_LAYOUT_MENUBAR_H
#define __GUI_LAYOUT_MENUBAR_H

// Higher-level headers
#include "gui/theme.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::lyt {

    struct menubar {
        static constexpr int HEIGHT = 20;

        tgui::Group::Ptr base;
        tgui::MenuBar::Ptr menus;
        tgui::Button::Ptr minimize_button;
        tgui::Button::Ptr maximize_button;
        tgui::Button::Ptr exit_button;

        /// <summary>
        /// Creates a menubar.
        /// </summary>
        /// <param name="th">The theme to use.</param>
        /// <returns>The created menubar.</returns>
        static menubar create(const theme& th);
    };

}

#endif
