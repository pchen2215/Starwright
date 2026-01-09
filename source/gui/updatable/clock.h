#ifndef __GUI_CLOCK_H
#define __GUI_CLOCK_H

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

// Forward declarations
class Inspector;
namespace gui { class binder; }
namespace gui { struct theme; }

namespace gui {

    class Clock {
        friend class binder;
    public:
        enum date_format: uint8 {
            DATE_FORMAT_DMY,
            DATE_FORMAT_MDY,
            DATE_FORMAT_EXTENDED,
        };
        enum time_format: uint8 {
            TIME_FORMAT_12_HR,
            TIME_FORMAT_24_HR
        };

        tgui::Group::Ptr wrapper;

        // Construction
        Clock();

        /// <summary>
        /// Creates the clock.
        /// </summary>
        /// <param name="th">The theme to use.</param>
        void create();

        /// <summary>
        /// Updates the clock internal state to reflect the current
        /// simulation state.
        /// </summary>
        /// <param name="ins">The inspector to use for querying data
        /// from the simulation.</param>
        void update(const Inspector& ins);

        /// <summary>
        /// Sets the date format used by the clock.
        /// </summary>
        /// <param name="format">The format.</param>
        void set_date_format(date_format format);

        /// <summary>
        /// Sets the time format used by the clock.
        /// </summary>
        /// <param name="format">The format.</param>
        void set_time_format(time_format format);

    private:
        date_format _date_format;
        time_format _time_format;
        tgui::Button::Ptr _date_button;
    };

}

#endif
