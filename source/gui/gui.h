#ifndef __GUI_H
#define __GUI_H

#include "window/window.h"
#include "utils/spatial/vec2.h"

#include <SFML/Graphics.hpp>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>

namespace gui {

    // GUI widget names
    namespace widget {

        constexpr const char* MAIN_PANEL = "MainPanel";
        constexpr const char* MAIN_VIEWPORT = "MainViewport";

    }

    class GUI {
    public:
        GUI();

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
        tgui::Panel::Ptr _main_panel;
        tgui::Panel::Ptr _main_viewport;

        // Window management
        tgui::GrowHorizontalLayout::Ptr _window_bar;
        std::vector<Window*> _windows;
        std::vector<tgui::ToggleButton::Ptr> _window_tabs;
        windowID _maximized_window;

        /// <summary>
        /// Binds a new window to the GUI.
        /// This function will handle creating callbacks and
        /// the window bar tab for the new window.
        /// </summary>
        /// <param name="window">The window to bind.</param>
        void bind_window(Window* window);

        /// <summary>
        /// Binds or rebinds callbacks for the window/tab pair with
        /// the given ID.
        /// </summary>
        /// <param name="id">The ID of the window to bind callbacks for.</param>
        void bind_callbacks(windowID id);

        // Window callbacks
        void on_window_minimize(windowID id);
        void on_window_maximize(windowID id);
        void on_window_close(windowID id);
    };

}

#endif
