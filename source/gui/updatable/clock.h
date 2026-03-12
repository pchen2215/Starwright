#ifndef __GUI_CLOCK_H
#define __GUI_CLOCK_H

// =======================================================================================

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

class game;
namespace gui { class binder; }
namespace sim { class view; }

namespace gui {

// =======================================================================================
// clock CLASS DEFINITION
// =======================================================================================

    class clock {
    public: // ===================================================================
        // PUBLIC MEMBERS

        friend class binder;

        // Width of the clock in logical pixels
        static constexpr i32 WIDTH = 275;

        // Text size used by the clock
        static constexpr i32 TEXT_SIZE = 13;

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
        void init();

        // =======================================================================
        // STATE MANAGEMENT

        /// <summary>
        /// Updates the clock state to reflect the current game and simulation
        /// state.
        /// </summary>
        /// <param name="g">The game.</param>
        /// <param name="v">The simulation data view.</param>
        void update(const game& g, const sim::view& v);

        /// <summary>
        /// Sets the time format used by the clock.
        /// </summary>
        /// <param name="f">The format.</param>
        void set_format(const format f) {
            _format = f;
        }
        
        // =======================================================================
        // ACCESS OPERATORS

        // Dereference operator
        tgui::Panel& operator*() {
            return *_base;
        }

        // Dereference operator
        const tgui::Panel& operator*() const {
            return *_base;
        }

        // Arrow operator
        tgui::Panel* operator->() {
            return _base.get();
        }

        // Arrow operator
        const tgui::Panel* operator->() const {
            return _base.get();
        }

        // =======================================================================
        // TYPE CAST OPERATORS

        // tgui::Widget::Ptr cast operator
        operator tgui::Widget::Ptr() const {
            return _base;
        }

        // tgui::Group::Ptr cast operator
        operator tgui::Group::Ptr() const {
            return _base;
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        format _format;

        // Core widgets
        tgui::Panel::Ptr _base;
        tgui::Label::Ptr _time_label;
        tgui::Label::Ptr _date_label;

        // Speed control widgets
        tgui::EditBox::Ptr _ctl_tps;
        tgui::ToggleButton::Ptr _ctl_pause;
        tgui::ToggleButton::Ptr _ctl_max;
        tgui::Button::Ptr _ctl_decrement;
        tgui::Button::Ptr _ctl_increment;

    };

}

// =======================================================================================
#endif
