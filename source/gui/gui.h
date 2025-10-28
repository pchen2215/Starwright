#ifndef __GUI_H
#define __GUI_H

#include "include.h"
#include "window/window.h"
#include "common/math/vec2.h"
#include "simulation/simulation.h"
#include "game/game_window.h"
#include "game/commands/commands.h"

namespace gui {

    // GUI widget names
    namespace widget {

        constexpr const char* MAIN_PANEL = "MainPanel";
        constexpr const char* TOPBAR_WRAPPER = "TopbarWrapper";
        constexpr const char* TOPBAR = "Topbar";
        constexpr const char* WINDOW_PORT = "WindowPort";
        constexpr const char* WINDOW_BAR = "WindowBar";

    }

    class GUI {
    public:
        GUI();

        /// <summary>
        /// Initializes the GUI.
        /// </summary>
        /// <param name="window">The game window.</param>
        /// <param name="simulation">The simulation.</param>
        /// <returns>true if the GUI was initialized successfully,
        /// else false.</returns>
        bool initialize(GameWindow& window, simulation& simulation, cmd::queue& cmd_queue);

        /// <summary>
        /// Updates the GUI's DPI scaling to match the game window's
        /// DPI scaling.
        /// </summary>
        void update_dpi();

        /// <summary>
        /// Handles an event.
        /// </summary>
        /// <param name="event">The event to handle.</param>
        void handle_event(const sf::Event& event);

        /// <summary>
        /// Updates and displays the GUI.
        /// </summary>
        void display();

        /// <summary>
        /// Checks if the cursor is on the map.
        /// </summary>
        /// <returns>true if the cursor is directly over the map,
        /// else false.</returns>
        bool cursor_on_map() const;

        /// <summary>
        /// Checks if a textfield in the GUI is focused.
        /// </summary>
        /// <returns>true if a textfield is focused,
        /// else false.</returns>
        bool textbox_focused() const;

    private:
        // References
        GameWindow* _game_window;
        simulation* _simulation;
        cmd::queue* _cmd_queue;

        // Main widgets
        tgui::Gui _gui;
        tgui::Panel::Ptr _main_panel;

        // Topbar
        tgui::Panel::Ptr _topbar;
        tgui::Label::Ptr _clock_date;
        tgui::Label::Ptr _clock_time;

        // Window management
        tgui::Panel::Ptr _window_port;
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
