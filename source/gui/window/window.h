#ifndef __GUI_WINDOW_H
#define __GUI_WINDOW_H

#include <SFML/Graphics.hpp>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>

namespace gui {

    using windowID = uint64;

    class Window {
        friend class GUI;
    public:
        Window() = delete;

        /// <summary>
        /// Value constructor.
        /// </summary>
        /// <param name="title">The title of the window.</param>
        Window(const std::string& title);

        /// <summary>
        /// Handles an event, if possible.
        /// </summary>
        /// <param name="event">The event to handle.</param>
        virtual void handle_event(const sf::Event& event);

        /// <summary>
        /// Checks if a editable text field is focused.
        /// </summary>
        /// <returns>true if an editable field is focused, else false.</returns>
        virtual bool text_field_focused() const;

    protected:
        tgui::ChildWindow::Ptr _window;
    };

}

#endif
