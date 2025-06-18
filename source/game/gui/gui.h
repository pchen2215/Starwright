#ifndef __GUI_H
#define __GUI_H

#include "widgets.h"
#include <SFML/Graphics.hpp>
#include <TGUI/TGUI.hpp>
#include <TGUI/AllWidgets.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>

namespace gui {

    constexpr int GAME_TITLE_TEXT_SIZE = 14;
    constexpr int WINDOW_TITLE_TEXT_SIZE = 14;
    constexpr int TEXT_SIZE = 12;

    constexpr int GAME_TITLE_HEIGHT = 25;
    constexpr int WINDOW_TITLE_HEIGHT = 20;

    constexpr tgui::Vector2f DEFAULT_WINDOW_POSITION = { 10, 10 };

    struct hierarchy {
        tgui::ChildWindow::Ptr main_window;
        tgui::Panel::Ptr main_window_panel;
        tgui::Tabs::Ptr topbar;
        tgui::Panel::Ptr main_panel;
        tgui::Panel::Ptr main_viewport;
    };

}

#endif
