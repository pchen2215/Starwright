#ifndef __GUI_CONSOLE_H
#define __GUI_CONSOLE_H

#include "gui/window/window.h"
#include "utils/spatial/vec2.h"

#include <SFML/Graphics.hpp>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>

namespace gui {

    constexpr tgui::Vector2f CONSOLE_DEFAULT_WINDOW_SIZE = { 500, 350 };

    class Console: public Window {
    public:
        Console();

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
        /// Handles an event, if possible.
        /// </summary>
        /// <param name="event">The event.</param>
        void handle_event(const sf::Event& event) override;

        /// <summary>
        /// Checks if an editable text field is focused.
        /// </summary>
        /// <returns>true if an editable field is focused, else false.</returns>
        bool text_field_focused() const override;

    private:
        tgui::ChatBox::Ptr _text_field;
        tgui::EditBox::Ptr _input_field;
        std::queue<std::string> _queue;
        std::list<std::string> _history;
        std::list<std::string>::const_iterator _history_it;
        uint64 _history_limit;

        // Callbacks
        void on_input();
    };

}

#endif
