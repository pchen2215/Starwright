#ifndef __GUI_LAYOUT_H
#define __GUI_LAYOUT_H

// Lower-level headers
#include "dockpanel.h"
#include "menubar.h"
#include "subwindow.h"
#include "toolbar.h"
#include "viewport.h"

// Higher-level headers
#include "common/math/vec2.h"
#include "gfx/gfx.h"
#include "gui/theme.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

// Forward declarations
namespace ev { class Dispatcher; }
namespace gui { class binder; }
class Game;
class Inspector;

namespace gui {

    class Layout {
        friend class binder;
    public:
        Layout();

        /// <summary>
        /// Creates the GUI layout.
        /// </summary>
        /// <param name="window">The window to attach the GUI to.</param>
        /// <param name="renderer">The renderer to use for the GUI.</param>
        void create(gfx::rwindow window, gfx::renderer renderer);

        /// <summary>
        /// Adds all subscribers to the event dispatcher.
        /// </summary>
        /// <param name="dispatcher">The dispatcher.</param>
        void subscribe_events(ev::Dispatcher& dispatcher);

        /// <summary>
        /// Passes an SDL event to the GUI layout.
        /// </summary>
        /// <param name="e">The SDL event.</param>
        /// <returns>true if the event was completely consumed by the
        /// GUI, else false.</returns>
        bool handle_event(const SDL_Event& e);

        /// <summary>
        /// Updates the GUI state to reflect the current game and
        /// simulation state.
        /// </summary>
        /// <param name="game">The game.</param>
        /// <param name="ins">The inspector to use for querying data
        /// from the simulation.</param>
        void update(const Game& game, const Inspector& ins);

        /// <summary>
        /// Displays all GUI elements in the layout.
        /// </summary>
        /// <param name="r">The renderer to use.</param>
        void display(gfx::renderer r);

        /// <summary>
        /// Retrieves the color theme used by the GUI layout.
        /// </summary>
        /// <returns>The theme.</returns>
        const theme& get_theme() const;

        /// <summary>
        /// Sets the color theme for the GUI. This function should be called
        /// before attempting to create() the GUI layout.
        /// </summary>
        /// <param name="th">The color theme to use.</param>
        void set_theme(const theme& th);

        /// <summary>
        /// Sets the DPI factor for the GUI.
        /// </summary>
        /// <param name="dpi">The DPI factor.</param>
        void set_dpi(float dpi);

        /// <summary>
        /// Sets the font for the GUI.
        /// </summary>
        /// <param name="file">The file containing the font.</param>
        void set_font(const std::string& file);

    private:
        // GUI
        tgui::Gui _base;
        tgui::Panel::Ptr _wrapper;
        tgui::Group::Ptr _wrap_group;
        tgui::Group::Ptr _lower_wrapper;

        // Widgets
        lyt::menubar _menubar;
        lyt::Toolbar _toolbar;
        lyt::dockpanel _dockpanel;
        lyt::Viewport _viewport;

        // Subwindow management
        lyt::SubwindowManager _subwindows;

        // Theme
        theme _theme;

        // Drag functionality
        bool _dragging;
        vec2 _drag_down;

        /// <summary>
        /// Displays or hides the border of the entire GUI layout.
        /// </summary>
        /// <param name="display">Whether or not the border should
        /// be displayed.</param>
        void toggle_window_border(bool display);

        /// <summary>
        /// Toggles the dockpanel on or off.
        /// </summary>
        void toggle_dockpanel() {
            if (_dockpanel.wrapper->getParentGui() == &_base) {
                _lower_wrapper->remove(_dockpanel.wrapper);
            } else _lower_wrapper->add(_dockpanel.wrapper);
        }

    };

}

#endif
