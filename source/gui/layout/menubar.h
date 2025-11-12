#ifndef __GUI_LAYOUT_MENUBAR_H
#define __GUI_LAYOUT_MENUBAR_H

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {
    namespace lyt {

        struct menubar {
            tgui::Panel::Ptr wrapper;
            tgui::MenuBar::Ptr menus;
            tgui::Button::Ptr close_button;
            tgui::Button::Ptr maximize_button;
            tgui::Button::Ptr minimize_button;
        };

        /// <summary>
        /// Creates a menubar for the GUI layout.
        /// </summary>
        /// <returns>The created menubar.</returns>
        menubar create_menubar();

    }
}

#endif
