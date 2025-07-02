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
        constexpr const char* WINDOW_BAR = "WindowBar";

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
        /// Sets the GUI's DPI scaling.
        /// </summary>
        /// <param name="dpi_scaling">The DPI scaling factor.</param>
        void set_dpi_scaling(float dpi_scaling);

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

        /// <summary>
        /// Checks if a textfield in the GUI is focused.
        /// </summary>
        /// <returns>true if a textfield is focused,
        /// else false.</returns>
        bool textbox_focused() const;

    private:
        // Main widgets
        tgui::Gui _gui;
        tgui::Panel::Ptr _main_panel;
        tgui::Panel::Ptr _main_viewport;

        // Window management
        std::vector<Window*> _windows;
        std::vector<tgui::ToggleButton::Ptr> _window_tabs;
        tgui::GrowHorizontalLayout::Ptr _window_bar;

        // Window maximizing
        struct maximize {
            Window* window = nullptr;
            tgui::Vector2f position;
            tgui::Vector2f size;
        };
        maximize _maximize;

        /// <summary>
        /// Binds a new window to the GUI.
        /// This function will handle creating callbacks and
        /// the window bar tab for the new window.
        /// </summary>
        /// <param name="window">A pointer to the window to bind.</param>
        void bind_window(Window* window);

        // Callbacks
        void cb_window_tab_lclick(windowID id);
        void cb_window_tab_rclick(windowID id);
        void cb_window_minimize(windowID id);
        void cb_window_unminimize(windowID id);
        void cb_window_maximize(windowID id);
        windowID cb_window_unmaximize();
        void cb_window_close(windowID id);
    };

}

#endif
