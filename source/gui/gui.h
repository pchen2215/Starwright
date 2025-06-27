#ifndef __GUI_H
#define __GUI_H

#include "utils/spatial/vec2.h"

#include <SFML/Graphics.hpp>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>

namespace gui {

    constexpr int WINDOW_TITLE_TEXT_SIZE = 14;
    constexpr int TEXT_SIZE = 14;

    constexpr int WINDOW_TITLE_HEIGHT = 20;

    // GUI widget names
    namespace widget {

        // Main widget hierarchy
        constexpr const char* MAIN_PANEL = "MainPanel";
        constexpr const char* MAIN_VIEWPORT = "MainViewport";

    }

    class GUI {
    public:
        GUI() = default;

        /// <summary>
        /// Initializes the GUI.
        /// </summary>
        /// <param name="window">The window.</param>
        /// <returns>true if the GUI was initialized successfully,
        /// else false.</returns>
        bool initialize(sf::RenderWindow& window);

        /// <summary>
        /// Handles an event.
        /// </summary>
        /// <param name="event">The event to handle.</param>
        void handle_event(const sf::Event& event);

        /// <summary>
        /// Renders the GUI.
        /// </summary>
        void render();

        /// <summary>
        /// Checks if the cursor is on the map viewport.
        /// </summary>
        /// <param name="cursor">The position of the cursor.</param>
        /// <returns>true if the cursor is directly over the viewport,
        /// else false.</returns>
        bool cursor_on_viewport(const vec2& cursor) const;

    private:
        tgui::Gui _gui;
    };

}

#endif
