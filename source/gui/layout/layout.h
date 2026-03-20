#ifndef __GUI_LAYOUT_H
#define __GUI_LAYOUT_H

#include "dockpanel.h"
#include "menubar.h"
#include "viewport.h"

#include "gfx/gfx.h"
#include "gui/theme.h"
#include "gui/updatable.h"
#include "gui/managers/window_manager.h"
#include "gui/widgets/special/toolbar.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

// Forward declarations
class game;
namespace gui { class binder; }
namespace sim { class view; }
namespace sys::evt { class router; }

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
        /// Makes all necessary subscriptions to the event router.
        /// </summary>
        /// <param name="rt">The router.</param>
        void subscribe_to_router(sys::evt::router& rt);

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
        /// <param name="g">The game.</param>
        /// <param name="v">The simulation data view.</param>
        void update(const game& g, const sim::view& v);

        /// <summary>
        /// Displays all GUI elements in the layout.
        /// </summary>
        /// <param name="r">The renderer to use.</param>
        void display(gfx::renderer r);

        /// <summary>
        /// Retrieves the color theme used by the GUI layout.
        /// </summary>
        /// <returns>The theme.</returns>
        const theme::data& get_theme() const;

        /// <summary>
        /// Sets the color theme for the GUI. This function should be called
        /// before attempting to create() the GUI layout.
        /// </summary>
        /// <param name="th">The color theme to use.</param>
        void set_theme(const theme::data& th);

        /// <summary>
        /// Sets the DPI factor for the GUI.
        /// </summary>
        /// <param name="dpi">The DPI factor.</param>
        void set_dpi(f32 dpi);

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
        widget::toolbar _toolbar;
        lyt::dockpanel _dockpanel;
        lyt::Viewport _viewport;

        // Updatables
        std::unordered_set<updatable*> _updatables;

        // Subwindows
        window_manager _wm;

        // Theme
        theme::data _theme;

        // Drag functionality
        bool _dragging;
        exl::vec2f _drag_down;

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
            if (_dockpanel->getParentGui() == &_base) {
                _lower_wrapper->remove(_dockpanel);
            } else _lower_wrapper->add(_dockpanel);
        }

    };

}

#endif
