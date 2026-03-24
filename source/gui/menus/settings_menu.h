#ifndef __GUI_SETTINGS_MENU_H
#define __GUI_SETTINGS_MENU_H

// =======================================================================================

#include "config.h"
#include "gui/updatable.h"
#include "gui/widgets/custom.h"
#include "gui/widgets/labeled.h"
#include "gui/widgets/tabpanels.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {

// =======================================================================================
// settings_menu CLASS DEFINITION
// =======================================================================================

    class settings_menu: public widget::custom<tgui::Group>, public updatable {
    private: // ==================================================================
        // PRIVATE MEMBERS

        enum tab: u8 {
            TAB_GAME = 0,
            TAB_CONTROLS,
            TAB_UI,
            TAB_VIDEO,
            __TAB_COUNT
        };

    public: // ===================================================================
        // PUBLIC MEMBERS

        // Constants
        static constexpr f32 WIDTH = 400;
        static constexpr f32 HEIGHT = 500;
        static constexpr f32 BUTTON_WIDTH = 80;
        static constexpr f32 BUTTON_HEIGHT = 20;

        // =======================================================================
        // CONSTRUCTION AND INITIALIZATION

        // Default constructor
        settings_menu() { }

        // Delete copy constructor
        settings_menu(const settings_menu&) = delete;

        // Delete move constructor
        settings_menu(settings_menu&&) = delete;        

        /// <summary>
        /// Initializes the settings menu.
        /// </summary>
        /// <param name="g">The game.</param>
        void init(game& g);

        // =======================================================================
        // STATE MANAGEMENT

        /// <summary>
        /// Updates the widget to the current game and simulation state.
        /// </summary>
        /// <param name="g">The game.</param>
        /// <param name="v">The data view of the simulation.</param>
        void update(const game& g, const sim::view& v) final;

        // =======================================================================
        // SETTINGS FUNCTIONALITY

        /// <summary>
        /// Displays the specified config data on the menu.
        /// </summary>
        /// <param name="s">The config data.</param>
        void display_settings(const config::data& s);

        // =======================================================================
        // CALLBACKS

        /// <summary>
        /// Sets the callback for the cancel button.
        /// </summary>
        /// <param name="f">The function.</param>
        /// <param name="...args">The arguments.</param>
        template <typename Func, typename... Args>
        void on_cancel(const Func& f, Args&&... args) {
            _cancel->onPress(f, std::forward<Args>(args)...);
        }

        // =======================================================================
        // ASSIGNMENT OPERATORS

        // Delete copy assignment operator
        settings_menu& operator=(const settings_menu&) = delete;

        // Delete copy assignment operator
        settings_menu& operator=(settings_menu&&) = delete;

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        // Widgets
        tgui::Button::Ptr _default;
        tgui::Button::Ptr _reset;
        tgui::Button::Ptr _cancel;
        tgui::Button::Ptr _apply;
        widget::tabpanels _tpanels;

        // Game menu fields

        // Controls menu fields

        // UI menu fields
        widget::labeled<tgui::EditBox> _field_dpi;

        // Video menu fields
        widget::labeled<tgui::EditBox> _field_fps;

        // Data
        config::data _curr;

        // =======================================================================
        // MENU INITIALIZATION

        /// <summary>
        /// Initializes the game menu.
        /// </summary>
        /// <param name="menu">The menu.</param>
        /// <param name="s">The settings config data.</param>
        void init_game_menu(tgui::Panel::Ptr m, const config::data& s);

        /// <summary>
        /// Initializes the controls menu.
        /// </summary>
        /// <param name="menu">The menu.</param>
        /// <param name="s">The settings config data.</param>
        void init_controls_menu(tgui::Panel::Ptr m, const config::data& s);

        /// <summary>
        /// Initializes the UI menu.
        /// </summary>
        /// <param name="menu">The menu.</param>
        /// <param name="s">The settings config data.</param>
        void init_ui_menu(tgui::Panel::Ptr m, const config::data& s);

        /// <summary>
        /// Initializes the video menu.
        /// </summary>
        /// <param name="menu">The menu.</param>
        /// <param name="s">The settings config data.</param>
        void init_video_menu(tgui::Panel::Ptr m, const config::data& s);

    };

}

// =======================================================================================
#endif
