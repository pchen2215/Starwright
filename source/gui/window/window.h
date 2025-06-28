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
        Window(windowID id, const std::string& title);

        /// <summary>
        /// Handles an event, if possible.
        /// </summary>
        /// <param name="event">The event to handle.</param>
        virtual void handle_event(const sf::Event& event);

    protected:
        windowID _id;
        tgui::ChildWindow::Ptr _window;
    };

}

#endif
