#ifndef __GUI_CLOCK_H
#define __GUI_CLOCK_H

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

class game;
namespace gui { class binder; }
namespace sim { class view; }

namespace gui {

    class Clock {
        friend class binder;
    public:
        // Enums
        enum format: u8 {
            TIME_FORMAT_12_HR,
            TIME_FORMAT_24_HR
        };

        // Constants
        static constexpr int WIDTH = 275;
        static constexpr int TEXT_SIZE = 13;

        // Clock wrapper widget
        tgui::Panel::Ptr wrapper;

        // Construction
        Clock();

        /// <summary>
        /// Creates the clock.
        /// </summary>
        /// <param name="th">The theme to use.</param>
        void create();

        /// <summary>
        /// Updates the clock state to reflect the current game and
        /// simulation state.
        /// </summary>
        /// <param name="g">The game.</param>
        /// <param name="v">The simulation data view.</param>
        void update(const game& g, const sim::view& v);

        /// <summary>
        /// Sets the time format used by the clock.
        /// </summary>
        /// <param name="f">The format.</param>
        void set_time_format(format f);

    private:
        format _time_format;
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

#endif
