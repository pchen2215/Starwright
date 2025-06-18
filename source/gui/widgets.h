#ifndef __GUI_WIDGETS_H
#define __GUI_WIDGETS_H

namespace gui {

    // GUI widget titles
    namespace widget {

        // Main widget hierarchy
        constexpr const char* MAIN_PANEL = "MainPanel";
        constexpr const char* MAIN_VIEWPORT = "MainViewport";

        // Console widgets
        namespace console {
            constexpr const char* CONSOLE = "Console";
            constexpr const char* TEXT_FIELD = "ConsoleTextField";
            constexpr const char* INPUT_FIELD = "ConsoleInputField";
        }

    }

}

#endif
