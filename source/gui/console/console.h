#ifndef __GUI_CONSOLE_H
#define __GUI_CONSOLE_H

#include "gui/include.h"
#include "gui/window/window.h"
#include "common/math/vec2.h"
#include "game/commands/commands.h"

namespace gui {

    class Console: public Window {
    public:
        Console(cmd::queue& cmd_queue);

        /// <summary>
        /// Logs a message to the console.
        /// </summary>
        /// <param name="message">The message to log.</param>
        void log(const std::string& message);

        /// <summary>
        /// Handles an event, if possible.
        /// </summary>
        /// <param name="event">The event.</param>
        void handle_event(const sf::Event& event) override;

    private:
        // Reference to command queue
        cmd::queue& _cmd_queue;

        tgui::ChatBox::Ptr _text_field;
        tgui::EditBox::Ptr _input_field;
        std::list<std::string> _history;
        std::list<std::string>::const_iterator _history_it;
        uint64 _history_limit;

        // Callbacks
        void on_input();
    };

}

#endif
