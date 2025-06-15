#ifndef __GUI_H
#define __GUI_H

// SDL
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

// TGUI
#include <TGUI/TGUI.hpp>
#include <TGUI/AllWidgets.hpp>
#include <TGUI/Backend/SDL-renderer.hpp>

namespace gui {

    // GUI widget titles
    namespace widget {

        constexpr const char* MAIN_WINDOW = "MainWindow";
        constexpr const char* MAIN_WINDOW_PANEL = "MainWindowPanel";
        constexpr const char* TOPBAR = "Topbar";
        constexpr const char* MAIN_PANEL = "MainPanel";

    }
}

#endif
