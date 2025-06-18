#ifndef __GUI_H
#define __GUI_H

#include <SFML/Graphics.hpp>
#include <TGUI/TGUI.hpp>
#include <TGUI/AllWidgets.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>

namespace gui {

    // GUI widget titles
    namespace widget {

        constexpr const char* MAIN_WINDOW = "MainWindow";
        constexpr const char* MAIN_WINDOW_PANEL = "MainWindowPanel";
        constexpr const char* TOPBAR = "Topbar";
        constexpr const char* MAIN_PANEL = "MainPanel";
        constexpr const char* MAP_VIEWPORT = "MapViewport";

    }
}

#endif
