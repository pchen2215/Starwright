#ifndef __GUI_CONSOLE_H
#define __GUI_CONSOLE_H

#include "utils/spatial/vec2.h"
#include <SFML/Graphics.hpp>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>

namespace gui {

    constexpr tgui::Vector2f CONSOLE_DEFAULT_WINDOW_SIZE = { 500, 350 };

    namespace widget {
        namespace console {

            constexpr const char* CONSOLE = "Console";
            constexpr const char* TEXT_FIELD = "ConsoleTextField";
            constexpr const char* INPUT_FIELD = "ConsoleInputField";

        }
    }

    class Console {
    public:
        Console();

        /// <summary>
        /// Creates the console window.
        /// </summary>
        /// <returns>A pointer to the console window.</returns>
        tgui::ChildWindow::Ptr create();

        /// <summary>
        /// Logs a message to the console.
        /// </summary>
        /// <param name="message">The message to log.</param>
        void log(const std::string& message);

        /// <summary>
        /// Retrieves the earliest requested valid console command.
        /// Removes the command from the queue.
        /// </summary>
        /// <returns>The earliest requested valid console command.
        /// If all commands have been executed, returns empty string.</returns>
        std::string get_command();

        /// <summary>
        /// Toggles the console window on or off.
        /// </summary>
        void toggle();

        /// <summary>
        /// Handles an event, if possible.
        /// </summary>
        /// <param name="event">The event.</param>
        void handle_event(const sf::Event& event);

    private:
        tgui::ChildWindow::Ptr _window;
        tgui::ChatBox::Ptr _text_field;
        tgui::EditBox::Ptr _input_field;
        std::queue<std::string> _queue;
        std::list<std::string> _history;
        std::list<std::string>::const_iterator _history_it;
        uint64 _history_limit;

        /// <summary>
        /// Checks if a given string represents a valid console command.
        /// </summary>
        /// <param name="st">The string.</param>
        /// <returns>true if the string represents a valid console command,
        /// else false.</returns>
        static bool is_valid_command(const std::string& st);

        // Callbacks
        void on_close();
        void on_input();
    };

}

#endif
