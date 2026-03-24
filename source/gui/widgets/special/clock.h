#ifndef __GUI_CLOCK_H
#define __GUI_CLOCK_H

// =======================================================================================

#include "gui/updatable.h"
#include "gui/widgets/custom.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

class game;

namespace gui::widget {

// =======================================================================================
// clock CLASS DEFINITION
// =======================================================================================

    class clock: public custom<tgui::Panel>, public updatable {
    public: // ===================================================================
        // PUBLIC MEMBERS

        // Constants
        static constexpr f32 WIDTH = 275;
        static constexpr f32 TEXT_SIZE = 13;

        enum format: u8 {
            FORMAT_12_HR,
            FORMAT_24_HR
        };

        // =======================================================================
        // CONSTRUCTION AND INITIALIZATION

        // Default constructor
        clock():
            _format(FORMAT_24_HR) { }

        /// <summary>
        /// Initializes the clock.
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

        /// <summary>
        /// Sets the time format used by the clock.
        /// </summary>
        /// <param name="f">The format.</param>
        void set_format(const format f) {
            _format = f;
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        format _format;

        // Core widgets
        tgui::Label::Ptr _time_label;
        tgui::Label::Ptr _date_label;

        // Speed control widgets
        tgui::EditBox::Ptr _ctl_tps;
        tgui::ToggleButton::Ptr _ctl_pause;
        tgui::ToggleButton::Ptr _ctl_max;
        tgui::Button::Ptr _ctl_decrement;
        tgui::Button::Ptr _ctl_increment;

        // =======================================================================
        // UTILITY FUNCTIONS

        /// <summary>
        /// Binds all callbacks for the clock.
        /// </summary>
        /// <param name="g">The game.</param>
        void bind_callbacks(game& g);

    };

}

// =======================================================================================
#endif
