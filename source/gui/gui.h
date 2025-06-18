#ifndef __GUI_H
#define __GUI_H

#include "widgets.h"
#include "console/console.h"

#include <SFML/Graphics.hpp>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>

namespace gui {

    constexpr int WINDOW_TITLE_TEXT_SIZE = 12;
    constexpr int TEXT_SIZE = 12;

    constexpr int WINDOW_TITLE_HEIGHT = 18;

    constexpr tgui::Vector2f DEFAULT_WINDOW_POSITION = { 10, 10 };

    struct hierarchy {
        tgui::Panel::Ptr main_panel;
        tgui::Panel::Ptr main_viewport;
    };

}

#endif
