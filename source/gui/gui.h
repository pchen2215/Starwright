#ifndef __GUI_H
#define __GUI_H

// =======================================================================================

#include "theme.h"
#include "updatable.h"

#include "tools/window_manager.h"
#include "widgets/special/menubar.h"
#include "widgets/special/toolbar.h"
#include "widgets/special/viewport.h"

#include "gfx/gfx.h"
#include "sys/event_router.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {

// =======================================================================================
// gui::gui CLASS DEFINITION
// =======================================================================================

    class gui: public updatable {

    public: // ===================================================================
        // PUBLIC MEMBERS

        // Constants
        static constexpr f32 WINDOW_BORDER_WIDTH = 2;

        // =======================================================================
        // CONSTRUCTORS

        // Default constructor
        gui():
            _drag(false) { }

        // Delete copy constructor
        gui(const gui&) = delete;

        // Delete move constructor
        gui(gui&&) = delete;

        // =======================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the GUI.
        /// </summary>
        /// <param name="g">The game.</param>
        /// <param name="window">The window to use.</param>
        /// <param name="renderer">The renderer to use.</param>
        void init(game& g, gfx::rwindow window, gfx::renderer renderer);

        /// <summary>
        /// Makes all necessary subscriptions to the event router.
        /// </summary>
        /// <param name="rt">The router.</param>
        void subscribe_to_router(sys::evt::router& rt);

        // =======================================================================
        // GUI FUNCTIONALITY

        /// <summary>
        /// Passes an SDL event to the GUI.
        /// </summary>
        /// <param name="g">The game.</param>
        /// <param name="e">The event.</param>
        void handle_event(game& g, const SDL_Event& e);

        /// <summary>
        /// Displays the GUI.
        /// </summary>
        /// <param name="r">The renderer to use.</param>
        void display(gfx::renderer r) {
            _viewport.display(r);
            _core.draw();
        }

        // =======================================================================
        // STATE MANAGEMENT

        /// <summary>
        /// Updates the GUI to the current game and simulation state.
        /// </summary>
        /// <param name="g">The game.</param>
        /// <param name="v">The data view of the simulation.</param>
        void update(const game& g, const sim::view& v) final {
            // Update static GUI elements
            _toolbar.update(g, v);
            _viewport.update(g, v);

            // Update other updatables
            for (updatable* u: _to_update) { u->update(g, v); }
        }

        // =======================================================================
        // MODIFIERS

        /// <summary>
        /// Sets the theme used by the GUI. This function should only be called
        /// once in program lifetime, before the GUI is initialized. 
        /// </summary>
        /// <param name="th">The theme.</param>
        void set_theme(const theme::data& th) {
            theme::apply(th);
            _theme = th;
        }

        /// <summary>
        /// Sets the font for the GUI.
        /// </summary>
        /// <param name="file">The file containing the font.</param>
        void set_font(const std::string& file) {
            _core.setFont(tgui::Font(file));
        }

        /// <summary>
        /// Sets the DPI scaling factor used by the GUI.
        /// </summary>
        /// <param name="dpi">The DPI.</param>
        void set_dpi(const f32 dpi) {
            _core.setRelativeView({ 0, 0, 1 / dpi, 1 / dpi });
            tgui::getBackend()->setFontScale(dpi);
        }

        // =======================================================================
        // ACCESSORS

        /// <summary>
        /// Returns the theme used by the GUI.
        /// </summary>
        /// <returns>The theme.</returns>
        const theme::data& get_theme() const {
            return _theme;
        }

        // =======================================================================
        // CALLBACKS



        // =======================================================================
        // ASSIGNMENT OPERATORS

        // Delete copy assignment operator
        gui& operator=(const gui&) = delete;

        // Delete move assignment operator
        gui& operator=(gui&&) = delete;

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        // Core members
        tgui::Gui _core;
        gfx::rwindow _window;
        theme::data _theme;

        // Layout widgets
        tgui::Panel::Ptr _base;
        tgui::Group::Ptr _content;

        // Main GUI elements
        widget::menubar _menubar;
        widget::toolbar _toolbar;
        widget::Viewport _viewport;

        // Tools
        std::unordered_set<updatable*> _to_update;
        window_manager _wm;

        // Drag logic
        mat::vec2f _drag_down;
        bool _drag;

        // =======================================================================
        // UTILITY FUNCTIONS

        /// <summary>
        /// Binds all callbacks for static GUI elements.
        /// </summary>
        /// <param name="g">The game.</param>
        void bind_callbacks(game& g);

    };

}

// =======================================================================================
#endif
